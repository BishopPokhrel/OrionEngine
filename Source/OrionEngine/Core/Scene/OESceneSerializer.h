#pragma once

#include <OrionEngine/Core/OERef.h>
#include <yaml-cpp/yaml.h>

#include <filesystem>
#include "OEScene.h"

#include <OrionEngine/Core/OEAssert.h>
#include <OrionEngine/Core/OECore.h>
#include <OrionEngine/Core/AssetManagement/OEAssetManager.h>

namespace OrionEngine
{
	using YAMLNode = YAML::Node;

	class OE_ENGINE_API OESceneSerializer
	{
	public:

		explicit OESceneSerializer(OEScene* scene, AssetManagement::OEAssetManager* assetManager)
			: m_Scene(scene), m_AssetManager(assetManager)
		{
			OE_CORE_ASSERT(m_Scene, "Scene is null!");
		}

		bool CreateOEProjectDirectory(const std::filesystem::path& projectDirPath);
		bool OpenOEProjectDirectory(const std::filesystem::path& projectPath);
		bool SerializeEntities(YAML::Emitter& out, const std::filesystem::path& path);
		bool SerializeScene();
		bool DeserializeScene(const std::filesystem::path& scenePath);

		bool DoesProjectExist(const std::string& projectName);

		const std::filesystem::path& GetCurrentProjectPath() const noexcept { return m_ProjectPath;  }

	private:

		bool DeserializeEntities(const YAMLNode& entityNodes); 

	private:

		OEScene* m_Scene = nullptr; 
		AssetManagement::OEAssetManager* m_AssetManager = nullptr;
		
		struct DirectoriesCreated
		{
			bool AssetDirectoryCreated = false;
			bool ScriptsDirectoryCreated = false;
			bool ProjectDirectoryCreated = false; 
			
			struct FilesCreated
			{
				bool ProjectFileCreated = false;
				bool SceneFileCreated = false;
			};
			
			struct FailedToCreateDirsOrFiles
			{
				// FILES
				bool FailedToCreateProjectFile = false;
				bool FailedToCreateSceneFile = false;

				// FOLDERS
				bool FailedToCreateAssetsDirectory = false;
				bool FailedToCreateScriptsDirectory = false;
				bool FailedToCreateProjectDirectory = false; 
			};

			Scope<FilesCreated> pFilesCreated = CreateScope<FilesCreated>();
			Scope<FailedToCreateDirsOrFiles> pFailedToCreateDirsOrFiles = CreateScope<FailedToCreateDirsOrFiles>();
		};

		DirectoriesCreated m_DirectoriesCreated;
		
		std::filesystem::path m_ProjectPath;
		std::filesystem::path m_ScenePath;
	};
}