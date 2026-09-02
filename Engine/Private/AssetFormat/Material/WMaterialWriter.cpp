#include "AssetFormat/Material/WMaterialWriter.h"
#include "AssetFormat/Material/WMaterialFormat.h"
#include "AssetFormat/Common/BinaryWriter.h"
#include "AssetFormat/Common/Hash.h"

#include <assimp/material.h>
#include <assimp/scene.h>
#include <assimp/texture.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include <vector>

namespace Winters::Asset
{
    namespace
    {
        enum class TextureSemantic
        {
            BaseColor,
            Normal,
            Specular,
            Emissive,
            Opacity,
            Orm,
            Metallic,
            Roughness,
            AmbientOcclusion,
        };

        std::wstring WidenAscii(const std::string& value)
        {
            return std::wstring(value.begin(), value.end());
        }

        std::string NarrowAscii(const std::wstring& value)
        {
            std::string output;
            output.reserve(value.size());
            for (const wchar_t character : value)
                output.push_back(static_cast<char>(character));
            return output;
        }

        std::string ToLowerAscii(std::string value)
        {
            std::transform(value.begin(), value.end(), value.begin(),
                [](const unsigned char character)
                {
                    return static_cast<char>(std::tolower(character));
                });
            return value;
        }

        std::string ToAssetToken(const std::string& value)
        {
            std::string output;
            output.reserve(value.size());
            for (const unsigned char character : value)
            {
                if (std::isalnum(character))
                    output.push_back(static_cast<char>(std::tolower(character)));
            }
            return output;
        }

        bool IsKnownImageExtension(const std::filesystem::path& path)
        {
            const std::string extension = ToLowerAscii(NarrowAscii(path.extension().wstring()));
            return extension == ".png" || extension == ".jpg" ||
                extension == ".jpeg" || extension == ".dds" ||
                extension == ".tga" || extension == ".bmp";
        }

        bool ContainsAny(const std::string& value,
            const std::initializer_list<const char*> markers)
        {
            for (const char* marker : markers)
            {
                if (value.find(marker) != std::string::npos)
                    return true;
            }
            return false;
        }

        bool HasSingleLetterMarker(const std::string& value, char marker)
        {
            const std::string prefix = std::string("_") + marker;
            size_t position = value.find(prefix);
            while (position != std::string::npos)
            {
                const size_t after = position + prefix.size();
                if (after == value.size() || value[after] == '_' || value[after] == '-')
                    return true;
                position = value.find(prefix, position + 1);
            }
            return false;
        }

        int ScoreSemantic(const std::filesystem::path& path, TextureSemantic semantic)
        {
            const std::string stem = ToLowerAscii(NarrowAscii(path.stem().wstring()));
            switch (semantic)
            {
            case TextureSemantic::BaseColor:
                return ContainsAny(stem,
                    { "basecolor", "base_color", "albedo", "diffuse", "_cm" }) ||
                    HasSingleLetterMarker(stem, 'd') ? 100 : 0;
            case TextureSemantic::Normal:
                return ContainsAny(stem, { "normal" }) ||
                    HasSingleLetterMarker(stem, 'n') ? 100 : 0;
            case TextureSemantic::Specular:
                return ContainsAny(stem, { "specular", "_spec" }) ||
                    HasSingleLetterMarker(stem, 's') ? 100 : 0;
            case TextureSemantic::Emissive:
                return ContainsAny(stem, { "emissive", "_em_", "_em" }) ||
                    HasSingleLetterMarker(stem, 'e') ? 100 : 0;
            case TextureSemantic::Opacity:
                return ContainsAny(stem, { "opacity", "alpha", "_opacity" }) ||
                    HasSingleLetterMarker(stem, 'o') ? 100 : 0;
            case TextureSemantic::Orm:
                return ContainsAny(stem,
                    { "_orm", "orm_", "_mra", "mra_", "_rma", "rma_" }) ? 120 : 0;
            case TextureSemantic::Metallic:
                return ContainsAny(stem,
                    { "metallic", "metalness", "_metal" }) ? 100 : 0;
            case TextureSemantic::Roughness:
                return ContainsAny(stem,
                    { "roughness", "_rough" }) ? 100 : 0;
            case TextureSemantic::AmbientOcclusion:
                return ContainsAny(stem,
                    { "ambientocclusion", "occlusion", "_ao_", "_ao" }) ? 100 : 0;
            default:
                return 0;
            }
        }

        char SemanticToken(TextureSemantic semantic)
        {
            switch (semantic)
            {
            case TextureSemantic::BaseColor: return 'd';
            case TextureSemantic::Normal: return 'n';
            case TextureSemantic::Specular: return 's';
            case TextureSemantic::Emissive: return 'e';
            case TextureSemantic::Opacity: return 'o';
            default: return '\0';
            }
        }

        std::filesystem::path FindTextureByFilename(
            const std::filesystem::path& root,
            const std::filesystem::path& requestedPath)
        {
            std::error_code error;
            if (root.empty() || !std::filesystem::is_directory(root, error))
                return {};

            const std::filesystem::path direct = root / requestedPath;
            if (std::filesystem::is_regular_file(direct, error))
                return direct;

            const std::filesystem::path filename = requestedPath.filename();
            size_t visited = 0;
            for (std::filesystem::recursive_directory_iterator iterator(
                    root,
                    std::filesystem::directory_options::skip_permission_denied,
                    error), end;
                iterator != end && !error && visited < 50000;
                iterator.increment(error), ++visited)
            {
                if (iterator->is_regular_file(error) &&
                    iterator->path().filename() == filename)
                    return iterator->path();
            }
            return {};
        }

        std::filesystem::path FindBestTexture(
            const std::filesystem::path& root,
            const char* materialName,
            TextureSemantic semantic)
        {
            std::error_code error;
            if (root.empty() || !std::filesystem::is_directory(root, error))
                return {};

            std::string materialToken = ToAssetToken(materialName ? materialName : "");
            if (materialToken.size() > 2 &&
                materialToken.compare(materialToken.size() - 2, 2, "mi") == 0)
                materialToken.resize(materialToken.size() - 2);
            int bestScore = 0;
            std::filesystem::path bestPath;
            size_t visited = 0;
            for (std::filesystem::recursive_directory_iterator iterator(
                    root,
                    std::filesystem::directory_options::skip_permission_denied,
                    error), end;
                iterator != end && !error && visited < 50000;
                iterator.increment(error), ++visited)
            {
                if (!iterator->is_regular_file(error) ||
                    !IsKnownImageExtension(iterator->path()))
                    continue;

                int score = ScoreSemantic(iterator->path(), semantic);
                if (0 == score)
                    continue;

                const std::string fileToken =
                    ToAssetToken(NarrowAscii(iterator->path().stem().wstring()));
                if (!materialToken.empty() &&
                    fileToken.find(materialToken) != std::string::npos)
                    score += 200;
                if (!materialToken.empty() &&
                    fileToken.rfind(materialToken, 0) == 0)
                {
                    const char slotToken = SemanticToken(semantic);
                    const size_t suffixPosition = materialToken.size();
                    if ('\0' != slotToken && suffixPosition < fileToken.size() &&
                        fileToken[suffixPosition] == slotToken)
                        score += 300;
                }

                if (score > bestScore ||
                    (score == bestScore && iterator->path() < bestPath))
                {
                    bestScore = score;
                    bestPath = iterator->path();
                }
            }
            return bestPath;
        }

        std::string SanitizeFilename(std::string value)
        {
            for (char& character : value)
            {
                const unsigned char byte = static_cast<unsigned char>(character);
                if (!std::isalnum(byte) && character != '_' &&
                    character != '-' && character != '.')
                    character = '_';
            }
            while (!value.empty() && (value.front() == '.' || value.front() == '_'))
                value.erase(value.begin());
            if (value.empty())
                value = "embedded";
            if (value.size() > 120)
                value.resize(120);
            return value;
        }

        std::string EmbeddedExtension(const aiTexture* texture)
        {
            std::string hint;
            if (texture)
            {
                for (const char character : texture->achFormatHint)
                {
                    if ('\0' == character)
                        break;
                    hint.push_back(static_cast<char>(
                        std::tolower(static_cast<unsigned char>(character))));
                }
            }
            if (hint == "jpg" || hint == "jpeg") return ".jpg";
            if (hint == "dds") return ".dds";
            if (hint == "tga") return ".tga";
            if (hint == "bmp") return ".bmp";
            return ".png";
        }

        std::filesystem::path WriteEmbeddedTexture(
            const aiTexture* texture,
            int textureIndex,
            const std::filesystem::path& outputDirectory)
        {
            if (!texture || !texture->pcData || 0 != texture->mHeight ||
                0 == texture->mWidth || outputDirectory.empty())
                return {};

            std::string filename = texture->mFilename.length > 0
                ? texture->mFilename.C_Str()
                : "texture_" + std::to_string(textureIndex);
            filename = SanitizeFilename(filename);
            if (!IsKnownImageExtension(WidenAscii(filename)))
                filename += EmbeddedExtension(texture);

            char prefix[32]{};
            sprintf_s(prefix, "embedded_%03d_", textureIndex);

            std::error_code error;
            const std::filesystem::path directory = outputDirectory / L"embedded";
            std::filesystem::create_directories(directory, error);
            if (error)
                return {};

            const std::filesystem::path outputPath =
                directory / WidenAscii(std::string(prefix) + filename);
            std::ofstream output(outputPath, std::ios::binary);
            if (!output)
                return {};
            output.write(reinterpret_cast<const char*>(texture->pcData), texture->mWidth);
            return output ? outputPath : std::filesystem::path{};
        }

        std::filesystem::path ResolveSourceTexture(
            const aiScene* scene,
            const std::filesystem::path& modelDirectory,
            const std::filesystem::path& searchRoot,
            const std::filesystem::path& outputDirectory,
            const aiString& texturePath)
        {
            const char* value = texturePath.C_Str();
            if (!value || '\0' == value[0])
                return {};

            if ('*' == value[0])
            {
                if (!scene)
                    return {};
                const auto embedded = scene->GetEmbeddedTextureAndIndex(value);
                return WriteEmbeddedTexture(
                    embedded.first, embedded.second, outputDirectory);
            }

            const std::filesystem::path requested = WidenAscii(value);
            std::error_code error;
            if (requested.is_absolute() &&
                std::filesystem::is_regular_file(requested, error))
                return requested;

            const std::filesystem::path besideModel = modelDirectory / requested;
            if (std::filesystem::is_regular_file(besideModel, error))
                return besideModel;

            const std::filesystem::path byName = modelDirectory / requested.filename();
            if (std::filesystem::is_regular_file(byName, error))
                return byName;

            return FindTextureByFilename(searchRoot, requested);
        }

        std::wstring MakePortableTexturePath(
            const std::filesystem::path& source,
            const std::filesystem::path& outputDirectory)
        {
            if (source.empty())
                return {};

            if (outputDirectory.empty())
                return source.lexically_normal().generic_wstring();

            std::error_code error;
            std::filesystem::create_directories(outputDirectory, error);
            if (error)
                return {};

            std::filesystem::path destination = outputDirectory / source.filename();
            if (source.lexically_normal() != destination.lexically_normal())
            {
                std::filesystem::copy_file(source, destination,
                    std::filesystem::copy_options::overwrite_existing, error);
                if (error)
                    return {};
            }

            return (outputDirectory.filename() / destination.filename()).generic_wstring();
        }

        bool TryGetAssimpTexture(const aiMaterial* material,
            TextureSemantic semantic,
            aiString& output)
        {
            if (!material)
                return false;

            switch (semantic)
            {
            case TextureSemantic::BaseColor:
                return AI_SUCCESS == material->GetTexture(aiTextureType_BASE_COLOR, 0, &output) ||
                    AI_SUCCESS == material->GetTexture(aiTextureType_DIFFUSE, 0, &output);
            case TextureSemantic::Normal:
                return AI_SUCCESS == material->GetTexture(aiTextureType_NORMALS, 0, &output) ||
                    AI_SUCCESS == material->GetTexture(aiTextureType_HEIGHT, 0, &output);
            case TextureSemantic::Specular:
                return AI_SUCCESS == material->GetTexture(aiTextureType_SPECULAR, 0, &output);
            case TextureSemantic::Emissive:
                return AI_SUCCESS == material->GetTexture(aiTextureType_EMISSIVE, 0, &output) ||
                    AI_SUCCESS == material->GetTexture(aiTextureType_EMISSION_COLOR, 0, &output);
            case TextureSemantic::Opacity:
                return AI_SUCCESS == material->GetTexture(aiTextureType_OPACITY, 0, &output);
            case TextureSemantic::Metallic:
                return AI_SUCCESS == material->GetTexture(aiTextureType_METALNESS, 0, &output);
            case TextureSemantic::Roughness:
                return AI_SUCCESS == material->GetTexture(aiTextureType_DIFFUSE_ROUGHNESS, 0, &output);
            case TextureSemantic::AmbientOcclusion:
                return AI_SUCCESS == material->GetTexture(aiTextureType_AMBIENT_OCCLUSION, 0, &output) ||
                    AI_SUCCESS == material->GetTexture(aiTextureType_LIGHTMAP, 0, &output);
            default:
                return false;
            }
        }

        const std::wstring* FindOverride(
            const std::unordered_map<std::string, std::wstring>* overrides,
            const char* materialName)
        {
            if (!overrides)
                return nullptr;
            const auto iterator = overrides->find(materialName ? materialName : "");
            return iterator == overrides->end() ? nullptr : &iterator->second;
        }

        std::wstring ResolveSlot(
            const aiScene* scene,
            const aiMaterial* material,
            const char* materialName,
            TextureSemantic semantic,
            const std::unordered_map<std::string, std::wstring>* overrides,
            const std::filesystem::path& modelDirectory,
            const WMaterialWriteOptions& options)
        {
            if (const std::wstring* overridePath =
                FindOverride(overrides, materialName))
            {
                const std::filesystem::path requested = *overridePath;
                std::error_code error;
                if (std::filesystem::is_regular_file(requested, error))
                    return MakePortableTexturePath(
                        requested, options.textureOutputDirectory);

                const std::filesystem::path found = FindTextureByFilename(
                    options.textureSearchRoot, requested);
                if (!found.empty())
                    return MakePortableTexturePath(
                        found, options.textureOutputDirectory);
                return *overridePath;
            }

            std::filesystem::path source;
            aiString assimpPath;
            if (TryGetAssimpTexture(material, semantic, assimpPath))
            {
                source = ResolveSourceTexture(scene, modelDirectory,
                    options.textureSearchRoot,
                    options.textureOutputDirectory,
                    assimpPath);
            }
            if (source.empty() && options.bAutoDiscoverTextures)
            {
                const std::filesystem::path& searchRoot =
                    options.textureSearchRoot.empty()
                    ? modelDirectory
                    : options.textureSearchRoot;
                source = FindBestTexture(searchRoot, materialName, semantic);
            }
            return MakePortableTexturePath(source, options.textureOutputDirectory);
        }

        void CopyPath(wchar_t (&destination)[WMAT_MAX_PATH],
            const std::wstring& source)
        {
            if (!source.empty())
                wcsncpy_s(destination, source.c_str(), _TRUNCATE);
        }
    }

    bool CWMaterialWriter::WriteFromAssimp(
        const aiScene* scene,
        const wchar_t* sourceModelPath,
        const wchar_t* outputPath,
        const WMaterialWriteOptions& options)
    {
        if (!scene || !outputPath)
            return false;

        const std::filesystem::path modelPath =
            sourceModelPath ? sourceModelPath : L"";
        const std::filesystem::path modelDirectory = modelPath.parent_path();

        CBinaryWriter writer;
        MaterialMetaHeader header{};
        std::memcpy(header.magic, WMAT_V2_MAGIC, 4);
        header.material_count = scene->mNumMaterials;
        writer.Write(header);

        for (uint32_t index = 0; index < scene->mNumMaterials; ++index)
        {
            const aiMaterial* material = scene->mMaterials[index];
            aiString materialName;
            if (material)
                material->Get(AI_MATKEY_NAME, materialName);
            const char* name = materialName.C_Str();

            MaterialEntryV2 entry{};
            entry.material_index = index;
            entry.material_hash = FNV1a(name);
            strncpy_s(entry.name, name ? name : "", _TRUNCATE);

            CopyPath(entry.base_color_path, ResolveSlot(scene, material, name,
                TextureSemantic::BaseColor, options.pDiffusePathOverrides,
                modelDirectory, options));
            CopyPath(entry.normal_path, ResolveSlot(scene, material, name,
                TextureSemantic::Normal, options.pNormalPathOverrides,
                modelDirectory, options));
            CopyPath(entry.specular_path, ResolveSlot(scene, material, name,
                TextureSemantic::Specular, options.pSpecularPathOverrides,
                modelDirectory, options));
            CopyPath(entry.emissive_path, ResolveSlot(scene, material, name,
                TextureSemantic::Emissive, options.pEmissivePathOverrides,
                modelDirectory, options));
            CopyPath(entry.opacity_path, ResolveSlot(scene, material, name,
                TextureSemantic::Opacity, options.pOpacityPathOverrides,
                modelDirectory, options));
            CopyPath(entry.orm_path, ResolveSlot(scene, material, name,
                TextureSemantic::Orm, options.pOrmPathOverrides,
                modelDirectory, options));
            CopyPath(entry.metallic_path, ResolveSlot(scene, material, name,
                TextureSemantic::Metallic, options.pMetallicPathOverrides,
                modelDirectory, options));
            CopyPath(entry.roughness_path, ResolveSlot(scene, material, name,
                TextureSemantic::Roughness, options.pRoughnessPathOverrides,
                modelDirectory, options));
            CopyPath(entry.ambient_occlusion_path, ResolveSlot(scene, material, name,
                TextureSemantic::AmbientOcclusion,
                options.pAmbientOcclusionPathOverrides,
                modelDirectory, options));

            writer.Write(entry);
        }

        return writer.SaveToFile(outputPath, WF_NONE);
    }
}
