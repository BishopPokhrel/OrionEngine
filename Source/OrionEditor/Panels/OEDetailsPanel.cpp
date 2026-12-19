#include "OEDetailsPanel.h"

#include <OrionEditor/UI/OEEditorTheme.h>
#include <OrionEngine/Core/AssetManagement/OEAssetManager.h>
#include <OrionEngine/Core/AssetManagement/DefaultEngineAssetTypes/OEMaterial.h>
#include <OrionEngine/Core/Scene/OESceneSerializer.h>

#include <OrionEngine/Core/OELogging.h>

#include <imgui.h>

#if defined(_WIN64)
#include <OrionEngine/OS/Windows/WindowsOSAPI.h>
#endif

namespace EditorUtils
{
	bool DrawIconTextBtn(const char* id, ImTextureID icon, const char* text, const ImVec2& size)
	{
		ImVec2 buttonPosition = ImGui::GetCursorScreenPos();

		if (!ImGui::Button(id, size))
			return false;

		ImDrawList* drawList = ImGui::GetWindowDrawList();

		ImVec2 iconSize(16.0f, 16.0f);
		ImVec2 iconPosition(buttonPosition.x + 8.0f, buttonPosition.y + (size.y - iconSize.y) * 0.5f);

		if (icon)
			drawList->AddImage(icon, iconPosition, ImVec2(iconPosition.x + iconSize.x, iconPosition.y + iconSize.y));

		ImVec2 textSize = ImGui::CalcTextSize(text);
		ImVec2 textPosition(iconPosition.x + iconSize.x + 8.0f, buttonPosition.y + (size.y - textSize.y) * 0.5f);

		drawList->AddText(textPosition, ImGui::GetColorU32(ImGuiCol_Text), text);

		return true;
	}
}

namespace OrionEngine::OrionEditor
{
	bool OEDetailsPanel::DrawEntityDetails()
	{
		OEEditorTheme::LoadEditorIcon("Add");

		if (m_EditorContext->SelectedEntity == ECS::INVALID_GAME_ENTITY_ID)
		{
			ImGui::TextDisabled("No entities selected yet.");
			ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.000f, 1.000f, 1.000f, 0.300f));
			ImGui::TextWrapped("Try selecting entities in the Scene Hierarchy Panel to inspect its properties here");
			ImGui::PopStyleColor();
			return false;
		}

		const ECS::OEGameEntityID entityID = m_EditorContext->SelectedEntity;
		const std::string entityName = m_Registry->GetEntityNameByID(entityID);

		ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.000f, 0.000f, 0.091f, 1.000f));
		ImGui::BeginChild("EntityHeader", ImVec2(0.0f, 82.0f), true);

		ImGui::PushFont(OEEditorTheme::SemiBoldFont);
		ImGui::TextColored(ImVec4(0.423f, 0.149f, 0.652f, 0.726f), "GAME ENTITY");
		ImGui::PopFont();
		ImGui::SameLine();
		ImGui::TextDisabled("| ID: %llu", static_cast<unsigned long long>(entityID));

		if (ImGui::InputText("##EntityName", m_OEDPDataNeeded.GameEntityDataNeeded->GameEntityNameBuffer, sizeof(m_OEDPDataNeeded.GameEntityDataNeeded->GameEntityNameBuffer)))
			m_Registry->SetEntityName(m_EditorContext->SelectedEntity, std::string(m_OEDPDataNeeded.GameEntityDataNeeded->GameEntityNameBuffer));

		ImGui::EndChild();
		ImGui::PopStyleColor();

		if (m_Registry->HasComponent<ECS::OETransformComponent>(m_EditorContext->SelectedEntity))
		{
			if (ImGui::CollapsingHeader("Transform Component"))
			{
				if (ECS::OETransformComponent* transform = m_Registry->GetComponent<ECS::OETransformComponent>(m_EditorContext->SelectedEntity))
				{
					if (ImGui::BeginTable("PositionTable", 4, ImGuiTableFlags_SizingStretchProp))
					{
						ImGui::TableSetupColumn("Property", ImGuiTableColumnFlags_WidthFixed, 75.0f);
						ImGui::TableSetupColumn("X");
						ImGui::TableSetupColumn("Y");
						ImGui::TableSetupColumn("Z");

						ImGui::TableNextRow();

						ImGui::TableSetColumnIndex(0);
						ImGui::Text("Position");

						ImGui::TableSetColumnIndex(1);
						ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
						ImGui::Button("X", ImVec2(24.0f, 22.0f));
						ImGui::PopStyleColor(2);
						ImGui::SameLine();
						ImGui::SetNextItemWidth(-1.0f);
						ImGui::DragFloat("##PositionX", &transform->Position.x, 0.1f, 0.0f, 0.0f, "%.2f");

						ImGui::TableSetColumnIndex(2);
						ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 1.0f, 0.0f, 1.0f));
						ImGui::Button("Y", ImVec2(24.0f, 22.0f));
						ImGui::PopStyleColor(2);
						ImGui::SameLine();
						ImGui::SetNextItemWidth(-1.0f);
						ImGui::DragFloat("##PositionY", &transform->Position.y, 0.1f, 0.0f, 0.0f, "%.2f");

						ImGui::TableSetColumnIndex(3);
						ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 0.0f, 1.0f, 1.0f));
						ImGui::Button("Z", ImVec2(24.0f, 22.0f));
						ImGui::PopStyleColor(2);
						ImGui::SameLine();
						ImGui::SetNextItemWidth(-1.0f);
						ImGui::DragFloat("##PositionZ", &transform->Position.z, 0.1f, 0.0f, 0.0f, "%.2f");

						ImGui::EndTable();
					}

					if (ImGui::BeginTable("RotationTable", 4, ImGuiTableFlags_SizingStretchProp))
					{
						ImGui::TableSetupColumn("Property", ImGuiTableColumnFlags_WidthFixed, 75.0f);
						ImGui::TableSetupColumn("X");
						ImGui::TableSetupColumn("Y");
						ImGui::TableSetupColumn("Z");

						ImGui::TableNextRow();

						ImGui::TableSetColumnIndex(0);
						ImGui::Text("Rotation");

						ImGui::TableSetColumnIndex(1);
						ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
						ImGui::Button("X", ImVec2(24.0f, 22.0f));
						ImGui::PopStyleColor(2);
						ImGui::SameLine();
						ImGui::SetNextItemWidth(-1.0f);
						ImGui::DragFloat("##RotationX", &transform->Rotation.x, 0.1f, 0.0f, 0.0f, "%.2f");

						ImGui::TableSetColumnIndex(2);
						ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 1.0f, 0.0f, 1.0f));
						ImGui::Button("Y", ImVec2(24.0f, 22.0f));
						ImGui::PopStyleColor(2);
						ImGui::SameLine();
						ImGui::SetNextItemWidth(-1.0f);
						ImGui::DragFloat("##RotationY", &transform->Rotation.y, 0.1f, 0.0f, 0.0f, "%.2f");

						ImGui::TableSetColumnIndex(3);
						ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 0.0f, 1.0f, 1.0f));
						ImGui::Button("Z", ImVec2(24.0f, 22.0f));
						ImGui::PopStyleColor(2);
						ImGui::SameLine();
						ImGui::SetNextItemWidth(-1.0f);
						ImGui::DragFloat("##RotationZ", &transform->Rotation.z, 0.1f, 0.0f, 0.0f, "%.2f");

						ImGui::EndTable();
					}

					if (ImGui::BeginTable("ScaleTable", 4, ImGuiTableFlags_SizingStretchProp))
					{
						ImGui::TableSetupColumn("Property", ImGuiTableColumnFlags_WidthFixed, 75.0f);
						ImGui::TableSetupColumn("X");
						ImGui::TableSetupColumn("Y");
						ImGui::TableSetupColumn("Z");

						ImGui::TableNextRow();

						ImGui::TableSetColumnIndex(0);
						ImGui::Text("Scale");

						ImGui::TableSetColumnIndex(1);
						ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
						ImGui::Button("X", ImVec2(24.0f, 22.0f));
						ImGui::PopStyleColor(2);
						ImGui::SameLine();
						ImGui::SetNextItemWidth(-1.0f);
						ImGui::DragFloat("##ScaleX", &transform->Scale.x, 0.1f, 0.0f, 0.0f, "%.2f");

						ImGui::TableSetColumnIndex(2);
						ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 1.0f, 0.0f, 1.0f));
						ImGui::Button("Y", ImVec2(24.0f, 22.0f));
						ImGui::PopStyleColor(2);
						ImGui::SameLine();
						ImGui::SetNextItemWidth(-1.0f);
						ImGui::DragFloat("##ScaleY", &transform->Scale.y, 0.1f, 0.0f, 0.0f, "%.2f");

						ImGui::TableSetColumnIndex(3);
						ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 0.0f, 1.0f, 1.0f));
						ImGui::Button("Z", ImVec2(24.0f, 22.0f));
						ImGui::PopStyleColor(2);
						ImGui::SameLine();
						ImGui::SetNextItemWidth(-1.0f);
						ImGui::DragFloat("##ScaleZ", &transform->Scale.z, 0.1f, 0.0f, 0.0f, "%.2f");

						ImGui::EndTable();
					}
				}
			}
		}

		if (m_Registry->HasComponent<ECS::OEPhysicsComponent>(m_EditorContext->SelectedEntity))
		{
			if (ImGui::CollapsingHeader("Physics Component"))
			{
				if (ECS::OEPhysicsComponent* physics = m_Registry->GetComponent<ECS::OEPhysicsComponent>(m_EditorContext->SelectedEntity))
				{
					ImGui::Text("Mass");
					ImGui::SameLine(100.0f);
					ImGui::SetNextItemWidth(-1.0f);
					ImGui::DragFloat("##Mass: ", &physics->Mass, 0.1f, 0.0f, 0.0f, "%.2f");

					// Velocity
					if (ImGui::BeginTable("VelocityTable", 4, ImGuiTableFlags_SizingStretchProp))
					{
						ImGui::TableSetupColumn("Property", ImGuiTableColumnFlags_WidthFixed, 75.0f);
						ImGui::TableSetupColumn("X");
						ImGui::TableSetupColumn("Y");
						ImGui::TableSetupColumn("Z");

						ImGui::TableNextRow();

						ImGui::TableSetColumnIndex(0);
						ImGui::Text("Velocity");

						ImGui::TableSetColumnIndex(1);
						ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
						ImGui::Button("X", ImVec2(24.0f, 22.0f));
						ImGui::PopStyleColor(2);
						ImGui::SameLine();
						ImGui::SetNextItemWidth(-1.0f);
						ImGui::DragFloat("##VelocityX", &physics->Velocity.x, 0.1f, 0.0f, 0.0f, "%.2f");

						ImGui::TableSetColumnIndex(2);
						ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 1.0f, 0.0f, 1.0f));
						ImGui::Button("Y", ImVec2(24.0f, 22.0f));
						ImGui::PopStyleColor(2);
						ImGui::SameLine();
						ImGui::SetNextItemWidth(-1.0f);
						ImGui::DragFloat("##VelocityY", &physics->Velocity.y, 0.1f, 0.0f, 0.0f, "%.2f");

						ImGui::TableSetColumnIndex(3);
						ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 0.0f, 1.0f, 1.0f));
						ImGui::Button("Z", ImVec2(24.0f, 22.0f));
						ImGui::PopStyleColor(2);
						ImGui::SameLine();
						ImGui::SetNextItemWidth(-1.0f);
						ImGui::DragFloat("##VelocityZ", &physics->Velocity.z, 0.1f, 0.0f, 0.0f, "%.2f");

						ImGui::EndTable();
					}

					// Acceleration

					if (ImGui::BeginTable("AccelerationTable", 4, ImGuiTableFlags_SizingStretchProp))
					{
						ImGui::TableSetupColumn("Property", ImGuiTableColumnFlags_WidthFixed, 75.0f);
						ImGui::TableSetupColumn("X");
						ImGui::TableSetupColumn("Y");
						ImGui::TableSetupColumn("Z");

						ImGui::TableNextRow();

						ImGui::TableSetColumnIndex(0);
						ImGui::Text("Acceleration");

						ImGui::TableSetColumnIndex(1);
						ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
						ImGui::Button("X", ImVec2(24.0f, 22.0f));
						ImGui::PopStyleColor(2);
						ImGui::SameLine();
						ImGui::SetNextItemWidth(-1.0f);
						ImGui::DragFloat("##AccelerationX", &physics->Accleration.x, 0.1f, 0.0f, 0.0f, "%.2f");

						ImGui::TableSetColumnIndex(2);
						ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 1.0f, 0.0f, 1.0f));
						ImGui::Button("Y", ImVec2(24.0f, 22.0f));
						ImGui::PopStyleColor(2);
						ImGui::SameLine();
						ImGui::SetNextItemWidth(-1.0f);
						ImGui::DragFloat("##AccelerationY", &physics->Accleration.y, 0.1f, 0.0f, 0.0f, "%.2f");

						ImGui::TableSetColumnIndex(3);
						ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 0.0f, 1.0f, 1.0f));
						ImGui::Button("Z", ImVec2(24.0f, 22.0f));
						ImGui::PopStyleColor(2);
						ImGui::SameLine();
						ImGui::SetNextItemWidth(-1.0f);
						ImGui::DragFloat("##AccelerationZ", &physics->Accleration.z, 0.1f, 0.0f, 0.0f, "%.2f");

						ImGui::EndTable();
					}

					ImGui::Text("Is Static");
					ImGui::SameLine(100.0f);
					ImGui::Checkbox("##IsStatic", &physics->IsStatic);

					ImGui::Text("Linear Drag");
					ImGui::SameLine(100.0f);
					ImGui::SetNextItemWidth(-1.0f);
					ImGui::DragFloat("##LinearDrag", &physics->LinearDrag, 0.1f, 0.0f, 0.0f, "%.2f");

					ImGui::Text("Radius");
					ImGui::SameLine(100.0f);
					ImGui::SetNextItemWidth(-1.0f);
					ImGui::DragFloat("##Radius", &physics->Radius, 0.1f, 0.0f, 0.0f, "%.2f");
				}
			}
		}

		if (m_Registry->HasComponent<ECS::OERenderableComponent>(m_EditorContext->SelectedEntity))
		{
			if (ImGui::CollapsingHeader("Renderable Component"))
			{
				if (ECS::OERenderableComponent* render = m_Registry->GetComponent<ECS::OERenderableComponent>(m_EditorContext->SelectedEntity))
				{
					ImGui::Text("Is Visible");
					ImGui::SameLine(100.0f);
					ImGui::Checkbox("##IsVisible", &render->b_Visible);

					// Material properties
					ImGui::Spacing();
					ImGui::Separator();
					ImGui::Spacing();

					ImGui::PushFont(OEEditorTheme::SemiBoldFont);
					ImGui::Text("Material");
					ImGui::PopFont();

					ImGui::Spacing();

					auto materialData = render->Material->GetMaterialData();
					const bool hasMaterial = materialData.MaterialAssetMetadata.IdentifierHandle != AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE;
					const bool hasTexture = render->Material->GetMaterialAlbedoTexture() && render->Material->GetMaterialAlbedoTexture()->GetTextureData().TextureAssetMetadata.IdentifierHandle != AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE;

					if (!hasMaterial)
					{
						const unsigned int addIcon = OEEditorTheme::GetEditorIcon("Add");

						if (EditorUtils::DrawIconTextBtn("AttachMaterial", addIcon, "Attach Material", ImVec2(150.0f, 30.0f)))
							ImGui::OpenPopup("Material Picker");
					}
					else
					{
						ImGui::Text("Albedo Color");
						ImGui::SameLine();
						if (ImGui::ColorPicker4("##AbledoColor", &materialData.AlbedoColor.x, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_DisplayRGB))
							render->Material->SetAlbedoColor(materialData.AlbedoColor);

						ImGui::Text("Metallic");
						ImGui::SameLine();
						if (ImGui::SliderFloat("##Metallic", &materialData.Metallic, 0.0f, 1.0f))
							render->Material->SetMetallic(materialData.Metallic);

						ImGui::Text("Roughness");
						ImGui::SameLine();
						if (ImGui::SliderFloat("##Roughness", &materialData.Roughness, 0.0f, 1.0f))
							render->Material->SetRoughness(materialData.Roughness);

						ImGui::Text("Ambient Occlusion");
						ImGui::SameLine();
						if (ImGui::SliderFloat("##AmbientOcclusion", &materialData.AmbientOcclusion, 0.0f, 1.0f))
							render->Material->SetAmbientOcclusion(materialData.AmbientOcclusion);

						ImGui::Spacing();

						if (!hasTexture)
						{
							const unsigned int addIcon = OEEditorTheme::GetEditorIcon("Add");

							if (EditorUtils::DrawIconTextBtn("AttachTexture", addIcon, "Attach Texture", ImVec2(150.0f, 30.0f)))
							{
								const std::filesystem::path& texturePath = OS::OpenWindowsFileDialog(
									L"Image Files (*.png;*.jpg;*.jpeg;*.bmp;*.hdr)\0"
									L"*.png;*.jpg;*.jpeg;*.bmp;*.hdr\0"
									L"All Files (*.*)\0"
									L"*.*\0\0"
								);

								if (!texturePath.empty())
								{
									std::string extension = texturePath.extension().string();
									std::transform(extension.begin(), extension.end(), extension.begin(), [](unsigned char character) { return static_cast<char>(std::tolower(character)); });

									const char* supportedExtensions[] = {
										".png", ".jpeg", ".jpg", ".bmp", ".hdr"
									};

									if (std::find(std::begin(supportedExtensions), std::end(supportedExtensions), extension) != std::end(supportedExtensions))
									{
										AssetManagement::OEAssetIdentifierHandle textureIdentifierHandle = m_Scene->GetAssetManager()->RegisterAsset(AssetManagement::OEAssetType::Texture, texturePath);

										if (textureIdentifierHandle != AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE)
										{
											Ref<AssetManagement::OETexture> texture = m_Scene->GetAssetManager()->LoadAsset<AssetManagement::OETexture>(textureIdentifierHandle);

											if (texture)
											{
												AssetManagement::OEAssetIdentifierHandle oldTextureIdentifierHandle = texture->GetTextureData().TextureAssetMetadata.IdentifierHandle;

												AssetManagement::OEAssetMetadata textureMetadata;
												textureMetadata.IdentifierHandle = textureIdentifierHandle;
												textureMetadata.Type = AssetManagement::OEAssetType::Texture;
												textureMetadata.Path = texturePath;

												texture->SetTextureAssetMetadata(textureMetadata);

												oldTextureIdentifierHandle = textureIdentifierHandle;

												render->Material->SetAlbedoTexture(texture);

											}
										}
										else
											ORION_ENGINE_ERROR("Failed to register asset at path ", texturePath.string());
									}
								}

							}
						}
					}
				}
			}
		}

		if (m_Registry->HasComponent<ECS::OECameraComponent>(m_EditorContext->SelectedEntity))
		{
			if (ImGui::CollapsingHeader("Camera Component"))
			{
				if (ECS::OECameraComponent* camera = m_Registry->GetComponent<ECS::OECameraComponent>(m_EditorContext->SelectedEntity))
				{
					ImGui::Text("Primary");
					ImGui::SameLine(100.0f);
					ImGui::Checkbox("##Primary", &camera->Primary);

					ImGui::Text("Near Clip");
					ImGui::SameLine(100.0f);
					ImGui::SetNextItemWidth(-1.0f);
					ImGui::DragFloat("##NearClip", &camera->NearClip, 0.1f, 0.0f, 0.0f, "%.2f");

					ImGui::Text("Far Clip");
					ImGui::SameLine(100.0f);
					ImGui::SetNextItemWidth(-1.0f);
					ImGui::DragFloat("##FarClip", &camera->FarClip, 0.1f, 0.0f, 0.0f, "%.2f");
				}
			}
		}

		if (m_Registry->HasComponent<ECS::OEScriptComponent>(m_EditorContext->SelectedEntity))
		{
			if (ImGui::CollapsingHeader("Script Component"))
			{
				if (ECS::OEScriptComponent* script = m_Registry->GetComponent<ECS::OEScriptComponent>(m_EditorContext->SelectedEntity))
				{
					strncpy_s(m_OEDPDataNeeded.ComponentDataNeeded->ScriptPathBuffer, sizeof(m_OEDPDataNeeded.ComponentDataNeeded->ScriptPathBuffer), script->ScriptPath.string().c_str(), _TRUNCATE);
					m_OEDPDataNeeded.ComponentDataNeeded->ScriptPathBuffer[sizeof(m_OEDPDataNeeded.ComponentDataNeeded->ScriptPathBuffer) - 1] = '\0';

					ImGui::Text("Script Path");
					ImGui::SameLine(100.0f);
					ImGui::SetNextItemWidth(-1.0f);
					ImGui::InputText("##ScriptPath", m_OEDPDataNeeded.ComponentDataNeeded->ScriptPathBuffer, sizeof(m_OEDPDataNeeded.ComponentDataNeeded->ScriptPathBuffer), ImGuiInputTextFlags_ReadOnly);

					ImGui::Spacing();

					if (ImGui::Button("Browse Script Files..."))
					{
						const std::filesystem::path updatedScriptPath = OS::OpenWindowsFileDialog(L"C# Script (*.cs)\0*.cs\0");
						
						if (!updatedScriptPath.empty())
						{
							AssetManagement::OEAssetIdentifierHandle existingScriptIdentifierHandle = m_Scene->GetAssetManager()->GetAssetIdentifierHandle(updatedScriptPath);
							AssetManagement::OEAssetIdentifierHandle registeredScriptIdentifierHandle = existingScriptIdentifierHandle == AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE ?
								m_Scene->GetAssetManager()->RegisterAsset(AssetManagement::OEAssetType::Script, updatedScriptPath) : AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE;

							const auto updatedScriptIdentifierHandle = existingScriptIdentifierHandle != AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE ? existingScriptIdentifierHandle :
								registeredScriptIdentifierHandle != AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE ? registeredScriptIdentifierHandle : AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE;

							if (updatedScriptIdentifierHandle != AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE)
							{
								script->ScriptPath = updatedScriptPath;
								script->ScriptIdentifierHandle = updatedScriptIdentifierHandle;
							}
							else
								ORION_ENGINE_WARNING("Failed to change script at path: ", updatedScriptPath, ". Registration failed.");
						}
					}
				}
			}
		}
		else
		{
			if (ImGui::Button("Attach Script"))
			{
				const std::filesystem::path scriptPath = OS::OpenWindowsFileDialog(L"C# Script (*.cs)\0*.cs\0");

				if (!scriptPath.empty())
				{
					if (!std::filesystem::exists(scriptPath))
						ORION_ENGINE_WARNING("Script file ", scriptPath.filename().string(), " does not exist at path: ", scriptPath.string());
					else
					{

						ECS::OEScriptComponent scriptComponent{};

						scriptComponent.ScriptPath = scriptPath;

						AssetManagement::OEAssetIdentifierHandle scriptIdentifierHandle = m_Scene->GetAssetManager()->GetAssetIdentifierHandle(scriptComponent.ScriptPath);
						AssetManagement::OEAssetIdentifierHandle registeredScriptIdentifierHandle = scriptIdentifierHandle == AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE ?
							m_Scene->GetAssetManager()->RegisterAsset(AssetManagement::OEAssetType::Script, scriptComponent.ScriptPath) : AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE;

						scriptComponent.ScriptIdentifierHandle = scriptIdentifierHandle != AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE ? scriptIdentifierHandle :
							registeredScriptIdentifierHandle != AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE ? registeredScriptIdentifierHandle : AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE;

						if (scriptComponent.ScriptIdentifierHandle != AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE)
							m_Registry->ScriptComponent.AddComponent(m_EditorContext->SelectedEntity, scriptComponent);
						else
							ORION_ENGINE_ERROR("Failed to add Script Component. Reason: Script Identifier Handle is invalid.");
					}
				}
			}
		}

		if (ImGui::BeginPopupModal("Material Picker", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
		{
			const char* materialTypeOptions[] = { "Default Material" };

			ImGui::Text("Materials");
			ImGui::SameLine();

			if (ImGui::BeginCombo("##MaterialType", materialTypeOptions[m_OEDPDataNeeded.MaterialDataNeeded->MaterialTypeCreationIndex]))
			{
				for (int n = 0; n < IM_ARRAYSIZE(materialTypeOptions); n++)
				{
					bool b_IsMaterialTypeSelected = (m_OEDPDataNeeded.MaterialDataNeeded->MaterialTypeCreationIndex == n);
					if (ImGui::Selectable(materialTypeOptions[n], b_IsMaterialTypeSelected))
						m_OEDPDataNeeded.MaterialDataNeeded->MaterialTypeCreationIndex = n;

					if (b_IsMaterialTypeSelected)
						ImGui::SetItemDefaultFocus();
				}

				ImGui::EndCombo();
			}

			ImGui::Spacing();

			if (ImGui::Button("Attach"))
			{
				if (ECS::OERenderableComponent* render = m_Registry->GetComponent<ECS::OERenderableComponent>(m_EditorContext->SelectedEntity))
				{
					const std::string materialName = entityName + "Material";
					const std::filesystem::path projectPath = m_Scene->GetSerializer()->GetCurrentProjectPath().parent_path();

					if (m_Scene->GetAssetManager()->CreateMaterialFile(projectPath, materialName))
					{
						const std::filesystem::path assetMaterialPath = projectPath / "Assets" / (materialName + ".oemat");
						const AssetManagement::OEAssetIdentifierHandle materialIdentifierHandle = m_Scene->GetAssetManager()->RegisterAsset(AssetManagement::OEAssetType::Material, assetMaterialPath);

						if (materialIdentifierHandle != AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE)
						{
							Ref<AssetManagement::OEMaterial> material = m_Scene->GetAssetManager()->LoadAsset<AssetManagement::OEMaterial>(materialIdentifierHandle);

							AssetManagement::OEAssetMetadata materialMetadata;
							materialMetadata.IdentifierHandle = materialIdentifierHandle;
							materialMetadata.Type = AssetManagement::OEAssetType::Material;
							materialMetadata.Path = assetMaterialPath;

							if (material)
							{
								material->SetMaterialAssetMetadata(materialMetadata);

								render->MaterialIdentifierHandle = materialIdentifierHandle;
								render->Material = material;

								ImGui::CloseCurrentPopup();
							}
						}
						else
							ORION_ENGINE_ERROR("Failed to register asset: ", materialName);
					}
				}
			}

			ImGui::SameLine();
			if (ImGui::Button("Cancel")) { ImGui::CloseCurrentPopup(); }
			ImGui::EndPopup();
		}

		if (ImGui::Button("+ Add New Component"))
			ImGui::OpenPopup("New Component");

		if (ImGui::BeginPopupModal("New Component", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
		{
			// Let the user choose the type of component
			// Options
			const char* componentTypeOptions[] = {
				"Transform Component", "Physics Component", "Renderable Component", "Camera Component"
			};

			ImGui::Text("Component Type");
			ImGui::SameLine();

			if (ImGui::BeginCombo("##ComponentType", componentTypeOptions[m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeCreationIndex]))
			{
				for (int n = 0; n < IM_ARRAYSIZE(componentTypeOptions); n++)
				{
					bool b_IsComponentTypeSelected = (m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeCreationIndex == n);
					if (ImGui::Selectable(componentTypeOptions[n], b_IsComponentTypeSelected))
						m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeCreationIndex = n;

					if (b_IsComponentTypeSelected)
						ImGui::SetItemDefaultFocus();
				}
				ImGui::EndCombo();
			}

			if (ImGui::Button("OK"))
			{
				if (m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeCreationIndex == 0)
				{
					if (!m_Registry->HasComponent<ECS::OETransformComponent>(m_EditorContext->SelectedEntity))
					{
						ECS::OETransformComponent transform;
						transform.Position = { 0.0f, 0.0f, 0.0f };
						transform.Rotation = { 0.0f, 0.0f, 0.0f };
						transform.Scale = { 1.0f, 1.0f, 1.0f };

						m_Registry->TransformComponent.AddComponent(m_EditorContext->SelectedEntity, transform);
					}
					else
						ImGui::Text("Entity %s with ID %llu already has a Transform Component!", entityName.c_str(), static_cast<unsigned long long>(m_EditorContext->SelectedEntity));
				}
				else if (m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeCreationIndex == 1)
				{
					if (!m_Registry->HasComponent<ECS::OEPhysicsComponent>(m_EditorContext->SelectedEntity))
					{
						ECS::OEPhysicsComponent physics;

						// All properties already set, no need to set them now like in transform component
						m_Registry->PhysicsComponent.AddComponent(m_EditorContext->SelectedEntity, physics);
					}
					else
						ImGui::Text("Entity %s with ID %llu already has a Physics Component!", entityName.c_str(), static_cast<unsigned long long>(m_EditorContext->SelectedEntity));
				}
				else if (m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeCreationIndex == 2)
				{
					if (!m_Registry->HasComponent<ECS::OERenderableComponent>(m_EditorContext->SelectedEntity))
					{
						ECS::OERenderableComponent render;
						render.b_Visible = true;
						OEEditorRenderCommands::InitializeRenderableRemaining(render);

						// Other propeties are smart pointers (Ref: std::shared_ptr) so we cannot exactly set the default properties smoothly
						// until they are set by the renderer, render system, or scene renderer
						// the editor should NOT know anything about the renderer or about the renderer pipeline
						// or architecure. It may know about the ECS, it may request creation, deletion, editon of game entities and components
						// but it should NOT know anything about how those things are rendered. 
						// Rendering is low level. The editor, which sits on top of the engine, uses the engine API, and does not use the renderer API
						// The engine only uses the renderer API to render all entities in a given scene
						m_Registry->RenderableComponent.AddComponent(m_EditorContext->SelectedEntity, render);
					}
					else
						ImGui::Text("Entity %s with ID %llu already has a Renderable Component!", entityName.c_str(), static_cast<unsigned long long>(m_EditorContext->SelectedEntity));
				}
				else if (m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeCreationIndex == 3)
				{
					if (!m_Registry->HasComponent<ECS::OECameraComponent>(m_EditorContext->SelectedEntity))
					{
						ECS::OECameraComponent cameraComp;

						// Camera property already set (see OEComponen.h)
						cameraComp.NearClip = 0.1f;
						cameraComp.FarClip = 1000.0f;
						cameraComp.Primary = true;

						m_Registry->CameraComponent.AddComponent(m_EditorContext->SelectedEntity, cameraComp);
					}
					else
						ImGui::Text("Entity %s with ID %llu already has a Camera Component!", entityName.c_str(), static_cast<unsigned long long>(m_EditorContext->SelectedEntity));
				}
				ImGui::CloseCurrentPopup();

				// cleanup after clsoing popup
				m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeCreationIndex = 0;
			}

			ImGui::SameLine();
			if (ImGui::Button("Cancel")) { ImGui::CloseCurrentPopup(); }
			ImGui::EndPopup();
		}

		if (ImGui::Button("Delete Component"))
			ImGui::OpenPopup("Delete Component");

		if (ImGui::BeginPopupModal("Delete Component", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
		{
			// Let the user choose the type of component they want to delete
			// Options
			const char* componentTypeOptions[] = {
				"Transform Component", "Physics Component", "Renderable Component", "Camera Component"
			};

			ImGui::Text("Component Type");
			ImGui::SameLine();
			if (ImGui::BeginCombo("##ComponentType", componentTypeOptions[m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeDeletionIndex]))
			{
				for (int n = 0; n < IM_ARRAYSIZE(componentTypeOptions); n++)
				{
					bool b_IsComponentTypeSelected = (m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeDeletionIndex == n);
					if (ImGui::Selectable(componentTypeOptions[n], b_IsComponentTypeSelected))
						m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeDeletionIndex = n;

					if (b_IsComponentTypeSelected)
						ImGui::SetItemDefaultFocus();
				}
				ImGui::EndCombo();
			}

			if (ImGui::Button("OK"))
			{
				if (m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeDeletionIndex == 0)
					m_Registry->TransformComponent.DeleteComponent(m_EditorContext->SelectedEntity);
				else if (m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeDeletionIndex == 1)
					m_Registry->PhysicsComponent.DeleteComponent(m_EditorContext->SelectedEntity);
				else if (m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeDeletionIndex == 2)
					m_Registry->RenderableComponent.DeleteComponent(m_EditorContext->SelectedEntity);
				else if (m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeDeletionIndex == 3)
					m_Registry->CameraComponent.DeleteComponent(m_EditorContext->SelectedEntity);
				ImGui::CloseCurrentPopup();

				// Cleanup after closing popup
				m_OEDPDataNeeded.ComponentDataNeeded->ComponentTypeDeletionIndex = 0;
			}

			ImGui::SameLine();
			if (ImGui::Button("Cancel")) { ImGui::CloseCurrentPopup(); }
			ImGui::EndPopup();
		}

		return true;
	}
	
	bool OEDetailsPanel::DrawDetailsPanel()
	{
		ImGui::Begin("Details");

		DrawEntityDetails();

		ImGui::End();
		return true;
	}
}