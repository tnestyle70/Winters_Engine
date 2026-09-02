// ModelAssetConverter.exe
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <assimp/Importer.hpp>
#include <assimp/config.h>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "AssetFormat/Anim/WAnimFormat.h"
#include "AssetFormat/Anim/WAnimWriter.h"
#include "AssetFormat/Anim/WSkelFormat.h"
#include "AssetFormat/Anim/WSkelLoader.h"
#include "AssetFormat/Anim/WSkelWriter.h"
#include "AssetFormat/Common/BinaryReader.h"
#include "AssetFormat/Common/BinaryWriter.h"
#include "AssetFormat/Common/WintersFileHeader.h"
#include "AssetFormat/Material/WMaterialFormat.h"
#include "AssetFormat/Material/WMaterialLoader.h"
#include "AssetFormat/Material/WMaterialWriter.h"
#include "AssetFormat/Mesh/WMeshFormat.h"
#include "AssetFormat/Mesh/WMeshWriter.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <filesystem>
#include <limits>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace Winters::Asset;

static std::string WideToUtf8(const std::wstring& s);

namespace
{
    constexpr char WMODEL_MAGIC[4] = { 'W', 'M', 'O', 'D' };

    enum class ModelSectionType : uint32_t
    {
        Mesh = 1,
        Material = 2,
        Skeleton = 3,
        Animation = 4,
    };

#pragma pack(push, 1)
    struct ModelMetaHeader
    {
        char magic[4];
        uint32_t sectionCount;
        uint32_t animationCount;
        uint32_t flags;
        uint32_t reserved[4];
    };

    struct ModelSectionDesc
    {
        uint32_t type;
        uint32_t index;
        uint64_t offset;
        uint64_t size;
        char name[40];
    };
#pragma pack(pop)

    static_assert(sizeof(ModelMetaHeader) == 32);
    static_assert(sizeof(ModelSectionDesc) == 64);

    struct ModelSection
    {
        ModelSectionType type{};
        std::string name;
        std::vector<uint8_t> bytes;
    };

    bool LoadSection(const std::filesystem::path& path,
        ModelSectionType type,
        const char expectedMagic[4],
        const std::string& name,
        std::vector<ModelSection>& outSections,
        const char alternateMagic[4] = nullptr)
    {
        std::vector<uint8_t> bytes;
        if (!CBinaryReader::LoadFileToMemory(path.c_str(), bytes) ||
            bytes.size() < sizeof(WintersFileHeader) + 4)
            return false;

        WintersFileHeader fileHeader{};
        std::memcpy(&fileHeader, bytes.data(), sizeof(fileHeader));
        const char* payloadMagic = reinterpret_cast<const char*>(
            bytes.data() + sizeof(WintersFileHeader));
        const bool hasExpectedMagic =
            std::memcmp(payloadMagic, expectedMagic, 4) == 0 ||
            (alternateMagic && std::memcmp(payloadMagic, alternateMagic, 4) == 0);
        if (std::memcmp(fileHeader.magic, WINTERS_MAGIC, 4) != 0 ||
            fileHeader.version_major != 1 ||
            fileHeader.flags != WF_NONE ||
            fileHeader.content_size != bytes.size() - sizeof(WintersFileHeader) ||
            !hasExpectedMagic)
            return false;

        outSections.push_back(ModelSection{ type, name, std::move(bytes) });
        return true;
    }

    bool WriteModelPackage(const std::filesystem::path& outputPath,
        const std::filesystem::path& meshPath,
        const std::filesystem::path& materialPath,
        const std::filesystem::path& skeletonPath,
        const std::vector<std::filesystem::path>& animationPaths)
    {
        std::vector<ModelSection> sections;
        if (!LoadSection(meshPath, ModelSectionType::Mesh, WMESH_MAGIC, {}, sections) ||
            !LoadSection(materialPath, ModelSectionType::Material, WMAT_MAGIC, {},
                sections, WMAT_V2_MAGIC))
            return false;

        if (!skeletonPath.empty() &&
            !LoadSection(skeletonPath, ModelSectionType::Skeleton, WSKEL_MAGIC, {}, sections))
            return false;

        for (const std::filesystem::path& animationPath : animationPaths)
        {
            if (!LoadSection(
                animationPath,
                ModelSectionType::Animation,
                WANIM_MAGIC,
                WideToUtf8(animationPath.stem().wstring()),
                sections))
                return false;
        }

        const uint64_t tableBytes = sizeof(ModelMetaHeader) +
            static_cast<uint64_t>(sections.size()) * sizeof(ModelSectionDesc);
        uint64_t payloadBytes = tableBytes;
        for (const ModelSection& section : sections)
            payloadBytes += section.bytes.size();
        if (payloadBytes > UINT32_MAX)
            return false;

        ModelMetaHeader header{};
        std::memcpy(header.magic, WMODEL_MAGIC, 4);
        header.sectionCount = static_cast<uint32_t>(sections.size());
        header.animationCount = static_cast<uint32_t>(animationPaths.size());
        header.flags = skeletonPath.empty() ? 0u : 1u;

        std::vector<ModelSectionDesc> descriptors(sections.size());
        uint64_t runningOffset = tableBytes;
        uint32_t animationIndex = 0;
        for (size_t i = 0; i < sections.size(); ++i)
        {
            const ModelSection& section = sections[i];
            ModelSectionDesc& descriptor = descriptors[i];
            descriptor.type = static_cast<uint32_t>(section.type);
            descriptor.index = ModelSectionType::Animation == section.type
                ? animationIndex++
                : 0u;
            descriptor.offset = runningOffset;
            descriptor.size = section.bytes.size();
            strncpy_s(descriptor.name, section.name.c_str(), _TRUNCATE);
            runningOffset += descriptor.size;
        }

        std::error_code error;
        if (!outputPath.parent_path().empty())
            std::filesystem::create_directories(outputPath.parent_path(), error);
        if (error)
            return false;

        CBinaryWriter writer;
        writer.Write(header);
        for (const ModelSectionDesc& descriptor : descriptors)
            writer.Write(descriptor);
        for (const ModelSection& section : sections)
            writer.WriteBytes(section.bytes.data(), section.bytes.size());
        return writer.SaveToFile(outputPath.c_str(), WF_NONE);
    }

    std::vector<std::filesystem::path> CollectAnimations(
        const std::filesystem::path& directory)
    {
        std::vector<std::filesystem::path> animations;
        std::error_code error;
        if (!std::filesystem::is_directory(directory, error))
            return animations;

        for (const std::filesystem::directory_entry& entry :
            std::filesystem::directory_iterator(directory, error))
        {
            if (error)
                break;
            if (entry.is_regular_file(error) &&
                entry.path().extension() == L".wanim")
                animations.push_back(entry.path());
        }
        std::sort(animations.begin(), animations.end());
        return animations;
    }

    class ScopedTempDirectory final
    {
    public:
        explicit ScopedTempDirectory(const std::filesystem::path& path)
            : m_path(path)
        {
            std::error_code error;
            std::filesystem::create_directories(m_path, error);
            m_valid = !error;
        }

        ~ScopedTempDirectory()
        {
            std::error_code error;
            std::filesystem::remove_all(m_path, error);
        }

        bool IsValid() const { return m_valid; }
        const std::filesystem::path& GetPath() const { return m_path; }

    private:
        std::filesystem::path m_path;
        bool m_valid = false;
    };
}

static std::wstring Utf8ToWide(const char* s)
{
    const int n = MultiByteToWideChar(CP_UTF8, 0, s, -1, nullptr, 0);
    std::wstring r(n > 0 ? n - 1 : 0, L'\0');
    if (n > 0) MultiByteToWideChar(CP_UTF8, 0, s, -1, r.data(), n);
    return r;
}

static std::string WideToUtf8(const std::wstring& s)
{
    const int n = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string r(n > 0 ? n - 1 : 0, '\0');
    if (n > 0) WideCharToMultiByte(CP_UTF8, 0, s.c_str(), -1, r.data(), n, nullptr, nullptr);
    return r;
}

static std::wstring SanitizeFileStem(const char* name, uint32_t fallbackIndex)
{
    std::string stem = (name && *name) ? name : ("anim_" + std::to_string(fallbackIndex));
    for (char& ch : stem)
    {
        switch (ch)
        {
        case '<': case '>': case ':': case '"': case '/': case '\\': case '|': case '?': case '*':
            ch = '_';
            break;
        default:
            break;
        }
    }
    return Utf8ToWide(stem.c_str());
}

static const aiScene* ReadScene(
    Assimp::Importer& importer,
    const std::wstring& path,
    bool bPretransformVertices = false)
{
    unsigned postFlags =
        aiProcess_Triangulate |
        aiProcess_ConvertToLeftHanded |
        aiProcess_GenNormals |
        aiProcess_CalcTangentSpace |
        aiProcess_LimitBoneWeights |
        aiProcess_JoinIdenticalVertices;

    if (bPretransformVertices)
    {
        importer.SetPropertyInteger(AI_CONFIG_PP_PTV_KEEP_HIERARCHY, 1);
        postFlags |= aiProcess_PreTransformVertices;
    }

    const std::string utf8 = WideToUtf8(path);
    return importer.ReadFile(utf8, postFlags);
}

static bool BuildSkelMap(const WSkelLoaded& ws, std::unordered_map<std::string, uint32_t>& out)
{
    out.clear();
    for (uint32_t i = 0; i < ws.header.bone_count; ++i)
    {
        out.emplace(ws.bones[i].name, i);
    }
    return !out.empty();
}

static int CmdModel(int argc, char** argv)
{
    if (argc < 4)
    {
        std::fprintf(stderr,
            "usage: <input.fbx> -o <output.wmodel> [--mirror-x] [--include-layers] "
            "[--pretransform] [--exclude-material <name>] "
            "[--texture-root <directory>] [--material-remap <name>=<path>] "
            "[--no-auto-textures] "
            "[--normal-remap <name>=<path>] [--specular-remap <name>=<path>] "
            "[--emissive-remap <name>=<path>] [--opacity-remap <name>=<path>] "
            "[--orm-remap <name>=<path>] [--metallic-remap <name>=<path>] "
            "[--roughness-remap <name>=<path>] [--ao-remap <name>=<path>] "
            "[--scale N]\n");
        return 2;
    }

    const std::wstring inputPath = Utf8ToWide(argv[1]);
    std::filesystem::path outputPath;
    std::filesystem::path textureSearchRoot;
    bool pretransformVertices = false;
    bool autoDiscoverTextures = true;
    std::unordered_set<std::string> excludedMaterialNames;
    std::unordered_map<std::string, std::wstring> diffusePathOverrides;
    std::unordered_map<std::string, std::wstring> normalPathOverrides;
    std::unordered_map<std::string, std::wstring> specularPathOverrides;
    std::unordered_map<std::string, std::wstring> emissivePathOverrides;
    std::unordered_map<std::string, std::wstring> opacityPathOverrides;
    std::unordered_map<std::string, std::wstring> ormPathOverrides;
    std::unordered_map<std::string, std::wstring> metallicPathOverrides;
    std::unordered_map<std::string, std::wstring> roughnessPathOverrides;
    std::unordered_map<std::string, std::wstring> ambientOcclusionPathOverrides;
    WMeshWriteOptions meshOptions;

    auto readMapping = [&](std::unordered_map<std::string, std::wstring>& destination,
        int& argumentIndex) -> bool
    {
        if (argumentIndex + 1 >= argc)
            return false;
        const std::string mapping = argv[++argumentIndex];
        const size_t separator = mapping.find('=');
        if (separator == std::string::npos || separator == 0 ||
            separator + 1 >= mapping.size())
            return false;
        destination[mapping.substr(0, separator)] =
            Utf8ToWide(mapping.substr(separator + 1).c_str());
        return true;
    };

    for (int i = 2; i < argc; ++i)
    {
        const std::string argument = argv[i];
        if (argument == "-o" && i + 1 < argc)
            outputPath = Utf8ToWide(argv[++i]);
        else if (argument == "--mirror-x")
            meshOptions.bMirrorX = true;
        else if (argument == "--include-layers")
            meshOptions.bIncludeLayerOverlays = true;
        else if (argument == "--pretransform")
            pretransformVertices = true;
        else if (argument == "--exclude-material" && i + 1 < argc)
            excludedMaterialNames.emplace(argv[++i]);
        else if (argument == "--texture-root" && i + 1 < argc)
            textureSearchRoot = Utf8ToWide(argv[++i]);
        else if (argument == "--no-auto-textures")
            autoDiscoverTextures = false;
        else if (argument == "--material-remap")
        {
            if (!readMapping(diffusePathOverrides, i))
            {
                std::fprintf(stderr, "invalid material remap\n");
                return 2;
            }
        }
        else if (argument == "--normal-remap")
        {
            if (!readMapping(normalPathOverrides, i)) return 2;
        }
        else if (argument == "--specular-remap")
        {
            if (!readMapping(specularPathOverrides, i)) return 2;
        }
        else if (argument == "--emissive-remap")
        {
            if (!readMapping(emissivePathOverrides, i)) return 2;
        }
        else if (argument == "--opacity-remap")
        {
            if (!readMapping(opacityPathOverrides, i)) return 2;
        }
        else if (argument == "--orm-remap")
        {
            if (!readMapping(ormPathOverrides, i)) return 2;
        }
        else if (argument == "--metallic-remap")
        {
            if (!readMapping(metallicPathOverrides, i)) return 2;
        }
        else if (argument == "--roughness-remap")
        {
            if (!readMapping(roughnessPathOverrides, i)) return 2;
        }
        else if (argument == "--ao-remap")
        {
            if (!readMapping(ambientOcclusionPathOverrides, i)) return 2;
        }
        else if (argument == "--scale" && i + 1 < argc)
            meshOptions.fScale = std::strtof(argv[++i], nullptr);
        else
        {
            std::fprintf(stderr, "unknown model arg: %s\n", argument.c_str());
            return 2;
        }
    }

    if (outputPath.empty() || outputPath.extension() != L".wmodel")
    {
        std::fprintf(stderr, "output must use the .wmodel extension\n");
        return 2;
    }
    if (!excludedMaterialNames.empty())
        meshOptions.pExcludedMaterialNames = &excludedMaterialNames;

    Assimp::Importer importer;
    const aiScene* scene = ReadScene(importer, inputPath, pretransformVertices);
    if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode)
    {
        std::fprintf(stderr, "assimp failed: %s\n", importer.GetErrorString());
        return 1;
    }

    bool skinned = false;
    for (uint32_t i = 0; i < scene->mNumMeshes; ++i)
    {
        if (scene->mMeshes[i] && scene->mMeshes[i]->HasBones())
        {
            skinned = true;
            break;
        }
    }
    if (skinned && pretransformVertices)
    {
        std::fprintf(stderr, "--pretransform is only valid for static models\n");
        return 2;
    }

    const std::filesystem::path tempPath =
        std::filesystem::temp_directory_path() /
        (L"ModelAssetConverter_" + std::to_wstring(GetCurrentProcessId()) +
            L"_" + std::to_wstring(GetTickCount64()));
    ScopedTempDirectory tempDirectory(tempPath);
    if (!tempDirectory.IsValid())
    {
        std::fprintf(stderr, "failed to create temporary conversion directory\n");
        return 1;
    }

    const std::filesystem::path meshPath = tempPath / L"model.wmesh";
    const std::filesystem::path materialPath = tempPath / L"model.wmat";
    const std::filesystem::path skeletonPath = skinned
        ? tempPath / L"model.wskel"
        : std::filesystem::path{};

    WSkelWriteResult skeletonResult;
    if (skinned)
    {
        if (!CWSkelWriter::WriteFromAssimp(scene, skeletonPath.c_str(), skeletonResult))
        {
            std::fprintf(stderr, "skeleton conversion failed\n");
            return 1;
        }
        meshOptions.pSkelNameToIdx = &skeletonResult.name_to_idx;
    }

    if (!CWMeshWriter::WriteFromAssimp(scene, meshPath.c_str(), meshOptions))
    {
        std::fprintf(stderr, "mesh conversion failed\n");
        return 1;
    }

    WMaterialWriteOptions materialOptions{};
    if (!diffusePathOverrides.empty())
        materialOptions.pDiffusePathOverrides = &diffusePathOverrides;
    if (!normalPathOverrides.empty())
        materialOptions.pNormalPathOverrides = &normalPathOverrides;
    if (!specularPathOverrides.empty())
        materialOptions.pSpecularPathOverrides = &specularPathOverrides;
    if (!emissivePathOverrides.empty())
        materialOptions.pEmissivePathOverrides = &emissivePathOverrides;
    if (!opacityPathOverrides.empty())
        materialOptions.pOpacityPathOverrides = &opacityPathOverrides;
    if (!ormPathOverrides.empty())
        materialOptions.pOrmPathOverrides = &ormPathOverrides;
    if (!metallicPathOverrides.empty())
        materialOptions.pMetallicPathOverrides = &metallicPathOverrides;
    if (!roughnessPathOverrides.empty())
        materialOptions.pRoughnessPathOverrides = &roughnessPathOverrides;
    if (!ambientOcclusionPathOverrides.empty())
        materialOptions.pAmbientOcclusionPathOverrides = &ambientOcclusionPathOverrides;
    materialOptions.textureSearchRoot = textureSearchRoot;
    materialOptions.textureOutputDirectory = outputPath.parent_path() / L"textures";
    materialOptions.bAutoDiscoverTextures = autoDiscoverTextures;
    if (!CWMaterialWriter::WriteFromAssimp(
        scene,
        inputPath.c_str(),
        materialPath.c_str(),
        materialOptions))
    {
        std::fprintf(stderr, "material conversion failed\n");
        return 1;
    }

    std::vector<std::filesystem::path> animationPaths;
    if (skinned)
    {
        const std::filesystem::path animationDirectory = tempPath / L"animations";
        std::error_code error;
        std::filesystem::create_directories(animationDirectory, error);
        if (error)
            return 1;

        for (uint32_t i = 0; i < scene->mNumAnimations; ++i)
        {
            const aiAnimation* animation = scene->mAnimations[i];
            const std::filesystem::path animationPath = animationDirectory /
                (SanitizeFileStem(animation->mName.C_Str(), i) + L".wanim");
            if (!CWAnimWriter::WriteFromAssimp(
                animation,
                scene,
                skeletonResult.skel_hash,
                animationPath.c_str()))
            {
                std::fprintf(stderr, "animation conversion failed at index %u\n", i);
                return 1;
            }
            animationPaths.push_back(animationPath);
        }
    }

    if (!WriteModelPackage(
        outputPath,
        meshPath,
        materialPath,
        skeletonPath,
        animationPaths))
    {
        std::fprintf(stderr, "wmodel package write failed\n");
        return 1;
    }

    std::wprintf(L"wrote %ls meshes=%u animations=%u\n",
        outputPath.c_str(),
        scene->mNumMeshes,
        scene->mNumAnimations);
    return 0;
}

static int CmdPack(int argc, char** argv)
{
    if (argc < 4)
    {
        std::fprintf(stderr,
            "usage: pack <input.wmesh> -o <output.wmodel> "
            "[--material <input.wmat>] [--skeleton <input.wskel>] "
            "[--anim <input.wanim>] [--anim-dir <directory>]\n");
        return 2;
    }

    const std::filesystem::path meshPath = Utf8ToWide(argv[1]);
    std::filesystem::path outputPath;
    std::filesystem::path materialPath;
    std::filesystem::path skeletonPath;
    std::vector<std::filesystem::path> animationPaths;

    for (int i = 2; i < argc; ++i)
    {
        const std::string argument = argv[i];
        if (argument == "-o" && i + 1 < argc)
            outputPath = Utf8ToWide(argv[++i]);
        else if (argument == "--material" && i + 1 < argc)
            materialPath = Utf8ToWide(argv[++i]);
        else if (argument == "--skeleton" && i + 1 < argc)
            skeletonPath = Utf8ToWide(argv[++i]);
        else if (argument == "--anim" && i + 1 < argc)
            animationPaths.emplace_back(Utf8ToWide(argv[++i]));
        else if (argument == "--anim-dir" && i + 1 < argc)
        {
            std::vector<std::filesystem::path> directoryAnimations =
                CollectAnimations(Utf8ToWide(argv[++i]));
            animationPaths.insert(
                animationPaths.end(), directoryAnimations.begin(), directoryAnimations.end());
        }
        else
        {
            std::fprintf(stderr, "unknown pack arg: %s\n", argument.c_str());
            return 2;
        }
    }

    if (outputPath.empty() || outputPath.extension() != L".wmodel")
    {
        std::fprintf(stderr, "output must use the .wmodel extension\n");
        return 2;
    }
    if (materialPath.empty())
    {
        materialPath = meshPath;
        materialPath.replace_extension(L".wmat");
    }
    if (skeletonPath.empty())
    {
        std::filesystem::path inferredSkeleton = meshPath;
        inferredSkeleton.replace_extension(L".wskel");
        if (std::filesystem::exists(inferredSkeleton))
            skeletonPath = inferredSkeleton;
    }

    std::sort(animationPaths.begin(), animationPaths.end());
    animationPaths.erase(
        std::unique(animationPaths.begin(), animationPaths.end()), animationPaths.end());
    if (!WriteModelPackage(
        outputPath,
        meshPath,
        materialPath,
        skeletonPath,
        animationPaths))
    {
        std::fprintf(stderr, "wmodel package write failed\n");
        return 1;
    }

    std::wprintf(L"wrote %ls animations=%zu\n", outputPath.c_str(), animationPaths.size());
    return 0;
}

static int CmdMesh(int argc, char** argv)
{
    if (argc < 4)
    {
        std::fprintf(stderr,
            "usage: mesh <input> -o <output> [--skel <wskel>] [--mirror-x] "
            "[--include-layers] [--pretransform] [--exclude-material <name>] "
            "[--material-remap <name>=<runtime-path>] [--scale N]\n");
        return 2;
    }

    const std::wstring inPath = Utf8ToWide(argv[1]);
    std::wstring outPath;
    std::wstring skelPath;
    bool bPretransformVertices = false;
    std::unordered_set<std::string> excludedMaterialNames;
    std::unordered_map<std::string, std::wstring> diffusePathOverrides;

    WMeshWriteOptions opt;
    for (int i = 2; i < argc; ++i)
    {
        const std::string arg = argv[i];
        if (arg == "-o" && i + 1 < argc)
            outPath = Utf8ToWide(argv[++i]);
        else if (arg == "--skel" && i + 1 < argc)
            skelPath = Utf8ToWide(argv[++i]);
        else if (arg == "--mirror-x")
            opt.bMirrorX = true;
        else if (arg == "--include-layers")
            opt.bIncludeLayerOverlays = true;
        else if (arg == "--pretransform")
            bPretransformVertices = true;
        else if (arg == "--exclude-material" && i + 1 < argc)
            excludedMaterialNames.emplace(argv[++i]);
        else if (arg == "--material-remap" && i + 1 < argc)
        {
            const std::string mapping = argv[++i];
            const size_t separator = mapping.find('=');
            if (separator == std::string::npos || separator == 0 || separator + 1 >= mapping.size())
            {
                std::fprintf(stderr, "invalid material remap: %s\n", mapping.c_str());
                return 2;
            }
            diffusePathOverrides[mapping.substr(0, separator)] =
                Utf8ToWide(mapping.substr(separator + 1).c_str());
        }
        else if (arg == "--scale" && i + 1 < argc)
            opt.fScale = std::strtof(argv[++i], nullptr);
        else
        {
            std::fprintf(stderr, "unknown mesh arg: %s\n", arg.c_str());
            return 2;
        }
    }

    if (outPath.empty())
    {
        std::fprintf(stderr, "missing -o\n");
        return 2;
    }

    if (!excludedMaterialNames.empty())
        opt.pExcludedMaterialNames = &excludedMaterialNames;

    WSkelLoaded ws;
    std::unordered_map<std::string, uint32_t> skelMap;
    if (!skelPath.empty())
    {
        if (!CWSkelLoader::Load(skelPath.c_str(), ws) || !BuildSkelMap(ws, skelMap))
        {
            std::fprintf(stderr, "failed to load wskel\n");
            return 1;
        }
        opt.pSkelNameToIdx = &skelMap;
    }

    Assimp::Importer importer;
    const aiScene* pScene = ReadScene(importer, inPath, bPretransformVertices);
    if (!pScene || (pScene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !pScene->mRootNode)
    {
        std::fprintf(stderr, "assimp failed: %s\n", importer.GetErrorString());
        return 1;
    }

    if (!CWMeshWriter::WriteFromAssimp(pScene, outPath.c_str(), opt))
    {
        std::fprintf(stderr, "write failed\n");
        return 1;
    }

    std::filesystem::path matPath(outPath);
    matPath.replace_extension(L".wmat");
    WMaterialWriteOptions materialOpt{};
    if (!diffusePathOverrides.empty())
        materialOpt.pDiffusePathOverrides = &diffusePathOverrides;
    if (!CWMaterialWriter::WriteFromAssimp(
        pScene,
        inPath.c_str(),
        matPath.c_str(),
        materialOpt))
    {
        std::fprintf(stderr, "material write failed\n");
        return 1;
    }

    std::wprintf(L"wrote %ls\n", outPath.c_str());
    std::wprintf(L"wrote %ls\n", matPath.c_str());
    return 0;
}

static int CmdMaterial(int argc, char** argv)
{
    if (argc < 4)
    {
        std::fprintf(stderr,
            "usage: material <input.fbx> -o <output.wmat> "
            "[--texture-root <directory>] [--no-auto-textures] "
            "[--material-remap <name>=<path>] [--normal-remap <name>=<path>] "
            "[--specular-remap <name>=<path>] [--emissive-remap <name>=<path>] "
            "[--opacity-remap <name>=<path>] [--orm-remap <name>=<path>] "
            "[--metallic-remap <name>=<path>] [--roughness-remap <name>=<path>] "
            "[--ao-remap <name>=<path>]\n");
        return 2;
    }

    const std::wstring inPath = Utf8ToWide(argv[1]);
    std::filesystem::path outPath;
    std::filesystem::path textureSearchRoot;
    bool autoDiscoverTextures = true;
    std::unordered_map<std::string, std::wstring> diffusePathOverrides;
    std::unordered_map<std::string, std::wstring> normalPathOverrides;
    std::unordered_map<std::string, std::wstring> specularPathOverrides;
    std::unordered_map<std::string, std::wstring> emissivePathOverrides;
    std::unordered_map<std::string, std::wstring> opacityPathOverrides;
    std::unordered_map<std::string, std::wstring> ormPathOverrides;
    std::unordered_map<std::string, std::wstring> metallicPathOverrides;
    std::unordered_map<std::string, std::wstring> roughnessPathOverrides;
    std::unordered_map<std::string, std::wstring> ambientOcclusionPathOverrides;

    auto readMapping = [&](std::unordered_map<std::string, std::wstring>& destination,
        int& argumentIndex) -> bool
    {
        if (argumentIndex + 1 >= argc)
            return false;
        const std::string mapping = argv[++argumentIndex];
        const size_t separator = mapping.find('=');
        if (separator == std::string::npos || separator == 0 ||
            separator + 1 >= mapping.size())
            return false;
        destination[mapping.substr(0, separator)] =
            Utf8ToWide(mapping.substr(separator + 1).c_str());
        return true;
    };

    for (int i = 2; i < argc; ++i)
    {
        const std::string arg = argv[i];
        if (arg == "-o" && i + 1 < argc)
            outPath = Utf8ToWide(argv[++i]);
        else if (arg == "--texture-root" && i + 1 < argc)
            textureSearchRoot = Utf8ToWide(argv[++i]);
        else if (arg == "--no-auto-textures")
            autoDiscoverTextures = false;
        else if (arg == "--material-remap")
        {
            if (!readMapping(diffusePathOverrides, i)) return 2;
        }
        else if (arg == "--normal-remap")
        {
            if (!readMapping(normalPathOverrides, i)) return 2;
        }
        else if (arg == "--specular-remap")
        {
            if (!readMapping(specularPathOverrides, i)) return 2;
        }
        else if (arg == "--emissive-remap")
        {
            if (!readMapping(emissivePathOverrides, i)) return 2;
        }
        else if (arg == "--opacity-remap")
        {
            if (!readMapping(opacityPathOverrides, i)) return 2;
        }
        else if (arg == "--orm-remap")
        {
            if (!readMapping(ormPathOverrides, i)) return 2;
        }
        else if (arg == "--metallic-remap")
        {
            if (!readMapping(metallicPathOverrides, i)) return 2;
        }
        else if (arg == "--roughness-remap")
        {
            if (!readMapping(roughnessPathOverrides, i)) return 2;
        }
        else if (arg == "--ao-remap")
        {
            if (!readMapping(ambientOcclusionPathOverrides, i)) return 2;
        }
        else
        {
            std::fprintf(stderr, "unknown material arg: %s\n", arg.c_str());
            return 2;
        }
    }
    if (outPath.empty())
    {
        std::fprintf(stderr, "missing -o\n");
        return 2;
    }

    Assimp::Importer importer;
    const aiScene* pScene = ReadScene(importer, inPath);
    if (!pScene || (pScene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !pScene->mRootNode)
    {
        std::fprintf(stderr, "assimp failed: %s\n", importer.GetErrorString());
        return 1;
    }

    WMaterialWriteOptions materialOptions{};
    if (!diffusePathOverrides.empty())
        materialOptions.pDiffusePathOverrides = &diffusePathOverrides;
    if (!normalPathOverrides.empty())
        materialOptions.pNormalPathOverrides = &normalPathOverrides;
    if (!specularPathOverrides.empty())
        materialOptions.pSpecularPathOverrides = &specularPathOverrides;
    if (!emissivePathOverrides.empty())
        materialOptions.pEmissivePathOverrides = &emissivePathOverrides;
    if (!opacityPathOverrides.empty())
        materialOptions.pOpacityPathOverrides = &opacityPathOverrides;
    if (!ormPathOverrides.empty())
        materialOptions.pOrmPathOverrides = &ormPathOverrides;
    if (!metallicPathOverrides.empty())
        materialOptions.pMetallicPathOverrides = &metallicPathOverrides;
    if (!roughnessPathOverrides.empty())
        materialOptions.pRoughnessPathOverrides = &roughnessPathOverrides;
    if (!ambientOcclusionPathOverrides.empty())
        materialOptions.pAmbientOcclusionPathOverrides = &ambientOcclusionPathOverrides;
    materialOptions.textureSearchRoot = textureSearchRoot;
    materialOptions.textureOutputDirectory = outPath.parent_path() / L"textures";
    materialOptions.bAutoDiscoverTextures = autoDiscoverTextures;

    if (!CWMaterialWriter::WriteFromAssimp(
        pScene, inPath.c_str(), outPath.c_str(), materialOptions))
    {
        std::fprintf(stderr, "material write failed\n");
        return 1;
    }

    std::wprintf(L"wrote %ls\n", outPath.c_str());
    return 0;
}

static int CmdSkel(int argc, char** argv)
{
    if (argc < 4)
    {
        std::fprintf(stderr, "usage: skel <input> -o <output>\n");
        return 2;
    }

    const std::wstring inPath = Utf8ToWide(argv[1]);
    std::wstring outPath;
    for (int i = 2; i < argc; ++i)
    {
        const std::string arg = argv[i];
        if (arg == "-o" && i + 1 < argc)
            outPath = Utf8ToWide(argv[++i]);
        else
        {
            std::fprintf(stderr, "unknown skel arg: %s\n", arg.c_str());
            return 2;
        }
    }
    if (outPath.empty())
    {
        std::fprintf(stderr, "missing -o\n");
        return 2;
    }

    Assimp::Importer importer;
    const aiScene* pScene = ReadScene(importer, inPath);
    if (!pScene || (pScene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !pScene->mRootNode)
    {
        std::fprintf(stderr, "assimp failed: %s\n", importer.GetErrorString());
        return 1;
    }

    WSkelWriteResult result;
    if (!CWSkelWriter::WriteFromAssimp(pScene, outPath.c_str(), result))
    {
        std::fprintf(stderr, "write failed\n");
        return 1;
    }

    std::wprintf(L"wrote %ls bones=%zu hash=0x%llx\n",
        outPath.c_str(),
        result.bone_order_by_index.size(),
        static_cast<unsigned long long>(result.skel_hash));
    return 0;
}

static int CmdAnim(int argc, char** argv)
{
    if (argc < 6)
    {
        std::fprintf(stderr, "usage: anim <input> --skel <wskel> -o <output_dir>\n");
        return 2;
    }

    const std::wstring inPath = Utf8ToWide(argv[1]);
    std::wstring skelPath;
    std::wstring outDir;
    for (int i = 2; i < argc; ++i)
    {
        const std::string arg = argv[i];
        if (arg == "--skel" && i + 1 < argc)
            skelPath = Utf8ToWide(argv[++i]);
        else if (arg == "-o" && i + 1 < argc)
            outDir = Utf8ToWide(argv[++i]);
        else
        {
            std::fprintf(stderr, "unknown anim arg: %s\n", arg.c_str());
            return 2;
        }
    }
    if (skelPath.empty() || outDir.empty())
    {
        std::fprintf(stderr, "missing --skel or -o\n");
        return 2;
    }

    WSkelLoaded ws;
    if (!CWSkelLoader::Load(skelPath.c_str(), ws))
    {
        std::fprintf(stderr, "failed to load wskel\n");
        return 1;
    }

    Assimp::Importer importer;
    const aiScene* pScene = ReadScene(importer, inPath);
    if (!pScene || (pScene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !pScene->mRootNode)
    {
        std::fprintf(stderr, "assimp failed: %s\n", importer.GetErrorString());
        return 1;
    }

    std::filesystem::create_directories(outDir);
    uint32_t ok = 0;
    for (uint32_t i = 0; i < pScene->mNumAnimations; ++i)
    {
        const aiAnimation* anim = pScene->mAnimations[i];
        const std::wstring stem = SanitizeFileStem(anim->mName.C_Str(), i);
        const std::filesystem::path outPath = std::filesystem::path(outDir) / (stem + L".wanim");
        if (CWAnimWriter::WriteFromAssimp(anim, pScene, ws.skelHash, outPath.c_str()))
        {
            ++ok;
            std::wprintf(L"wrote %ls\n", outPath.c_str());
        }
    }

    std::printf("animations=%u/%u\n", ok, pScene->mNumAnimations);
    return ok == pScene->mNumAnimations ? 0 : 1;
}

static int CmdInfo(int argc, char** argv)
{
    if (argc < 2)
    {
        std::fprintf(stderr, "usage: info <wmodel|wmesh|wmat|wskel|wanim>\n");
        return 2;
    }

    const std::wstring path = Utf8ToWide(argv[1]);
    std::vector<uint8_t> file;
    if (!CBinaryReader::LoadFileToMemory(path.c_str(), file))
    {
        std::fprintf(stderr, "failed to read file\n");
        return 1;
    }

    try
    {
        CBinaryReader r(file.data(), file.size());
        const auto fh = r.Read<WintersFileHeader>();
        if (std::memcmp(fh.magic, WINTERS_MAGIC, 4) != 0 || fh.content_size > r.Remaining())
        {
            std::fprintf(stderr, "not a winters file\n");
            return 1;
        }

        const char* magic = reinterpret_cast<const char*>(r.Peek());
        if (std::memcmp(magic, WMESH_MAGIC, 4) == 0)
        {
            const auto h = r.Read<MeshMetaHeader>();
            std::printf("[Mesh] submeshes=%u bones=%u vertices=%u indices=%u stride=%u\n",
                h.submesh_count, h.bone_count, h.total_vertex_count, h.total_index_count, h.vertex_stride);
        }
        else if (std::memcmp(magic, WSKEL_MAGIC, 4) == 0)
        {
            WSkelLoaded ws;
            if (!CWSkelLoader::Load(path.c_str(), ws)) return 1;
            std::printf("[Skel] bones=%u sockets=%u hash=0x%llx\n",
                ws.header.bone_count, ws.header.socket_count,
                static_cast<unsigned long long>(ws.skelHash));
            if (ws.header.bone_count > 0)
                std::printf("  bone[0]=%s parent=%d\n", ws.bones[0].name, ws.bones[0].parent_index);
        }
        else if (std::memcmp(magic, WANIM_MAGIC, 4) == 0)
        {
            const auto h = r.Read<AnimMetaHeader>();
            const size_t channelBytes = static_cast<size_t>(h.channel_count) * sizeof(AnimChannel);
            uint64_t skelHash = 0;
            if (channelBytes <= r.Remaining())
            {
                r.Skip(channelBytes);
                if (r.Remaining() >= sizeof(WAnimTrailer))
                {
                    const uint8_t* trailerPos = r.Peek() + r.Remaining() - sizeof(WAnimTrailer);
                    WAnimTrailer trailer{};
                    std::memcpy(&trailer, trailerPos, sizeof(trailer));
                    skelHash = trailer.skel_hash;
                }
            }

            std::printf("[Anim] channels=%u duration_ticks=%.3f ticks=%.3f keys=%u events=%u skel_hash=0x%llx\n",
                h.channel_count, h.duration_ticks, h.ticks_per_second, h.total_key_count, h.event_count,
                static_cast<unsigned long long>(skelHash));
        }
        else if (std::memcmp(magic, WMODEL_MAGIC, 4) == 0)
        {
            const auto modelHeader = r.Read<ModelMetaHeader>();
            if (0 == modelHeader.sectionCount || modelHeader.sectionCount > 4096 ||
                sizeof(ModelSectionDesc) > r.Remaining() / modelHeader.sectionCount)
                return 1;

            std::vector<ModelSectionDesc> descriptors(modelHeader.sectionCount);
            if (!descriptors.empty())
                r.ReadBytes(descriptors.data(), descriptors.size() * sizeof(ModelSectionDesc));

            std::printf("[Model] sections=%u animations=%u skeleton=%s\n",
                modelHeader.sectionCount,
                modelHeader.animationCount,
                0 != (modelHeader.flags & 1u) ? "yes" : "no");
            for (const ModelSectionDesc& descriptor : descriptors)
            {
                std::printf("  section type=%u index=%u size=%llu name=%s\n",
                    descriptor.type,
                    descriptor.index,
                    static_cast<unsigned long long>(descriptor.size),
                    descriptor.name);

                if (descriptor.type != static_cast<uint32_t>(ModelSectionType::Material) ||
                    descriptor.offset > fh.content_size ||
                    descriptor.size > fh.content_size - descriptor.offset)
                    continue;

                WMaterialLoaded material;
                const uint8_t* section = file.data() + sizeof(WintersFileHeader) +
                    static_cast<size_t>(descriptor.offset);
                if (!CWMaterialLoader::LoadFromMemory(
                    section, static_cast<size_t>(descriptor.size), material))
                    return 1;

                std::printf("    material-version=%u count=%u\n",
                    material.isV2 ? 2u : 1u,
                    material.header.material_count);
                if (material.isV2 && !material.entriesV2.empty())
                {
                    const auto& entry = material.entriesV2[0];
                    std::wprintf(
                        L"    first=%S base=%ls normal=%ls specular=%ls emissive=%ls orm=%ls\n",
                        entry.name,
                        entry.base_color_path,
                        entry.normal_path,
                        entry.specular_path,
                        entry.emissive_path,
                        entry.orm_path);
                }
            }
        }
        else if (std::memcmp(magic, WMAT_MAGIC, 4) == 0 ||
            std::memcmp(magic, WMAT_V2_MAGIC, 4) == 0)
        {
            WMaterialLoaded wm;
            if (!CWMaterialLoader::Load(path.c_str(), wm)) return 1;
            std::printf("[Material] version=%u materials=%u\n",
                wm.isV2 ? 2u : 1u,
                wm.header.material_count);
            if (wm.isV2 && !wm.entriesV2.empty())
            {
                const auto& entry = wm.entriesV2[0];
                std::wprintf(
                    L"  material[0]=%S base=%ls normal=%ls specular=%ls emissive=%ls orm=%ls\n",
                    entry.name,
                    entry.base_color_path,
                    entry.normal_path,
                    entry.specular_path,
                    entry.emissive_path,
                    entry.orm_path);
            }
            else if (!wm.entries.empty())
            {
                const auto& e = wm.entries[0];
                std::wprintf(L"  material[0]=%S diffuse=%ls\n",
                    e.name,
                    e.diffuse_path);
            }
        }
        else
        {
            std::fprintf(stderr, "unknown payload magic\n");
            return 1;
        }
        return 0;
    }
    catch (...)
    {
        return 1;
    }
}

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        std::fprintf(stderr,
            "usage: ModelAssetConverter <input.fbx> -o <output.wmodel> [options]\n"
            "       ModelAssetConverter pack <input.wmesh> -o <output.wmodel> [parts...]\n"
            "       ModelAssetConverter material <input.fbx> -o <output.wmat> [options]\n"
            "       ModelAssetConverter info <asset-file>\n");
        return 2;
    }

    const std::string cmd = argv[1];
    if (cmd == "model") return CmdModel(argc - 1, argv + 1);
    if (cmd == "pack") return CmdPack(argc - 1, argv + 1);
    if (cmd == "material") return CmdMaterial(argc - 1, argv + 1);
    if (cmd == "info") return CmdInfo(argc - 1, argv + 1);
    return CmdModel(argc, argv);
}
