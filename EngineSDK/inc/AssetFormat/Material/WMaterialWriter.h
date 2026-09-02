#pragma once
#include "WintersAPI.h"

#include <string>
#include <filesystem>
#include <unordered_map>

struct aiScene;

namespace Winters::Asset
{
    struct WMaterialWriteOptions
    {
        const std::unordered_map<std::string, std::wstring>* pDiffusePathOverrides = nullptr;
        const std::unordered_map<std::string, std::wstring>* pNormalPathOverrides = nullptr;
        const std::unordered_map<std::string, std::wstring>* pSpecularPathOverrides = nullptr;
        const std::unordered_map<std::string, std::wstring>* pEmissivePathOverrides = nullptr;
        const std::unordered_map<std::string, std::wstring>* pOpacityPathOverrides = nullptr;
        const std::unordered_map<std::string, std::wstring>* pOrmPathOverrides = nullptr;
        const std::unordered_map<std::string, std::wstring>* pMetallicPathOverrides = nullptr;
        const std::unordered_map<std::string, std::wstring>* pRoughnessPathOverrides = nullptr;
        const std::unordered_map<std::string, std::wstring>* pAmbientOcclusionPathOverrides = nullptr;
        std::filesystem::path textureSearchRoot;
        std::filesystem::path textureOutputDirectory;
        bool bAutoDiscoverTextures = true;
    };

    class CWMaterialWriter
    {
    public:
        static bool WriteFromAssimp(const aiScene* pScene,
                                    const wchar_t* pSourceModelPath,
                                    const wchar_t* pOutPath,
                                    const WMaterialWriteOptions& opt = {});
    };
}
