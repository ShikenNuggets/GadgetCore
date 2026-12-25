#pragma once

#include <array>
#include <optional>

#include <GCore/Logger.hpp>
#include <GCore/FatalError.hpp>
#include <GCore/Window.hpp>
#include <GCore/Graphics/MeshLoader.hpp>
#include <GCore/Graphics/Vertex.hpp>
#include <GCore/Graphics/GPU/GpuBuffer.hpp>
#include <GCore/Graphics/GPU/GpuCommandBuffer.hpp>
#include <GCore/Graphics/GPU/GpuDevice.hpp>
#include <GCore/Graphics/GPU/GpuPipeline.hpp>
#include <GCore/Math/Math.hpp>

#include "DemoBase.hpp"

namespace GadgetCoreDemos
{
	struct alignas(16) CameraBinding
	{
		Gadget::Matrix4F projection;
		Gadget::Matrix4F view;
	};

	struct alignas(16) ModelBinding
	{
		Gadget::Matrix4F modelMatrix;
		Gadget::Matrix4F normalMatrix;
	};

	struct alignas(16) PointLightBinding
	{
		Gadget::Vector4F position;
		Gadget::Vector4F color;
		float constant;
		float linear;
		float quadratic;
	};

	struct alignas(16) SpotLightBinding
	{
		Gadget::Vector4F position;
		Gadget::Vector4F direction;
		float cutOff;
		float outerCutoff;
		Gadget::Vector4F color;
		float constant;
		float linear;
		float quadratic;
	};

	struct alignas(16) DirectionalLightBinding
	{
		Gadget::Vector4F direction;
		Gadget::Vector4F color;
	};

	static constexpr int gMaxLights = 8;
	struct alignas(16) LightsBinding
	{
		std::array<PointLightBinding, gMaxLights> pointLights = std::array<PointLightBinding, gMaxLights>();
		std::array<SpotLightBinding, gMaxLights> spotLights = std::array<SpotLightBinding, gMaxLights>();
		std::array<DirectionalLightBinding, gMaxLights> directionalLights = std::array<DirectionalLightBinding, gMaxLights>();
		int numPointLights = 0;
		int numSpotLights = 0;
		int numDirLights = 0;
	};

	struct alignas(16) CameraViewBinding
	{
		Gadget::Vector4F viewPos;
	};

	struct alignas(16) MaterialBinding
	{
		Gadget::Vector4F color;
	};

	class Demo3 final : public DemoBase
	{
	public:
		Demo3()
			: DemoBase(Gadget::RenderAPI::SDLGPU, "Demo3")
			, resizeHandle(window.EventHandler().OnWindowResized.Add([this](int32_t width, int32_t height)
			{
				GADGET_LOG_INFO("Window resized to {}x{}", width, height);
				binding.projection = Gadget::Matrix4F::PerspectiveGPU(45.0f, static_cast<float>(width) / static_cast<float>(height), 0.001f, 10'000.0f);
			}))
			, keyDownHandle(window.EventHandler().OnButtonDown.Add([this](Gadget::ButtonId buttonId)
			{
				switch (buttonId)
				{
					case Gadget::ButtonId::Keyboard_W:
						bHoldingW = true;
						break;
					case Gadget::ButtonId::Keyboard_S:
						bHoldingS = true;
						break;
					case Gadget::ButtonId::Keyboard_A:
						bHoldingA = true;
						break;
					case Gadget::ButtonId::Keyboard_D:
						bHoldingD = true;
						break;
					case Gadget::ButtonId::Keyboard_1:
						bHolding1 = true;
						break;
					case Gadget::ButtonId::Keyboard_2:
						bHolding2 = true;
						break;
					case Gadget::ButtonId::Keyboard_Left:
						bHoldingLeft = true;
						break;
					case Gadget::ButtonId::Keyboard_Right:
						bHoldingRight = true;
						break;
					case Gadget::ButtonId::Keyboard_Up:
						bHoldingUp = true;
						break;
					case Gadget::ButtonId::Keyboard_Down:
						bHoldingDown = true;
						break;
					case Gadget::ButtonId::Keyboard_F10:
						window.ToggleMaximize();
						break;
					case Gadget::ButtonId::Keyboard_F11:
						window.ToggleFullscreen();
						break;
					default:
						break;
				}
			}))
			, keyUpHandle(window.EventHandler().OnButtonUp.Add([this](Gadget::ButtonId buttonId)
			{
				switch (buttonId)
				{
					case Gadget::ButtonId::Keyboard_W:
						bHoldingW = false;
						break;
					case Gadget::ButtonId::Keyboard_S:
						bHoldingS = false;
						break;
					case Gadget::ButtonId::Keyboard_A:
						bHoldingA = false;
						break;
					case Gadget::ButtonId::Keyboard_D:
						bHoldingD = false;
						break;
					case Gadget::ButtonId::Keyboard_1:
						bHolding1 = false;
						break;
					case Gadget::ButtonId::Keyboard_2:
						bHolding2 = false;
						break;
					case Gadget::ButtonId::Keyboard_Left:
						bHoldingLeft = false;
						break;
					case Gadget::ButtonId::Keyboard_Right:
						bHoldingRight = false;
						break;
					case Gadget::ButtonId::Keyboard_Up:
						bHoldingUp = false;
						break;
					case Gadget::ButtonId::Keyboard_Down:
						bHoldingDown = false;
						break;
					default:
						break;
				}
			}))
		{
			binding.projection = Gadget::Matrix4F::PerspectiveGPU(45.0f, static_cast<float>(window.GetWidth()) / static_cast<float>(window.GetHeight()), 0.001f, 10'000.0f);
			binding.view = Gadget::Matrix4F::Identity();

			const auto pathStr = "Assets/Models/Monkey.obj";
			const auto modelData = Gadget::MeshLoader::LoadMeshFromFile(pathStr);
			if (modelData.meshes.empty())
			{
				GADGET_FATAL_ERROR("Model data from path \"{}\" had zero valid meshes", pathStr);
			}

			modelVertexBuffer.emplace(*window.GetGpuDevice(), modelData.meshes[0].vertices);
			modelIndexBuffer.emplace(*window.GetGpuDevice(), modelData.meshes[0].indices);
			graphicsPipeline.emplace(*window.GetGpuDevice(), "Shaders/bin/StandardVertex.spv", "Shaders/bin/StandardFragment.spv", 2, 3);

			modelBinding.modelMatrix = Gadget::Matrix4F::Identity();
			modelBinding.normalMatrix = Gadget::Matrix4F::Identity();

			lightsBinding.directionalLights[0] = DirectionalLightBinding{ Gadget::Vector4F(-1.0f, -1.0f, -1.0f, 0.0f).Normal(), Gadget::Vector4F(1.0f, 1.0f, 1.0f, 1.0f) };
			lightsBinding.numDirLights = 1;

			materialBinding.color = Gadget::Vector4F(1.0f, 1.0f, 1.0f, 1.0f);
		}

		SDL_AppResult Iterate() override
		{
			static constexpr auto rotateSpeed = 0.25f;
			if (bHoldingLeft)
			{
				cameraRotation *= Gadget::Math::ToQuaternion(Gadget::EulerF(0.0f, rotateSpeed, 0.0f));
			}
			else if (bHoldingRight)
			{
				cameraRotation *= Gadget::Math::ToQuaternion(Gadget::EulerF(0.0f, -rotateSpeed, 0.0f));
			}

			if (bHoldingUp)
			{
				cameraRotation *= Gadget::Math::ToQuaternion(Gadget::EulerF(rotateSpeed, 0.0f, 0.0f));
			}
			else if (bHoldingDown)
			{
				cameraRotation *= Gadget::Math::ToQuaternion(Gadget::EulerF(-rotateSpeed, 0.0f, 0.0f));
			}

			auto asEuler = Gadget::Math::ToEuler(cameraRotation);
			asEuler.z = 0.0f; // Lock roll
			cameraRotation = Gadget::Math::ToQuaternion(asEuler);

			const auto forwardDir = cameraRotation * Gadget::Vector3F::Forward();
			const auto rightDir = cameraRotation * Gadget::Vector3F::Right();
			const auto upDir = Gadget::Vector3F::Up();

			static constexpr auto moveSpeed = 0.01f;
			if (bHoldingW)
			{
				cameraPosition += forwardDir * moveSpeed;
			}
			else if (bHoldingS)
			{
				cameraPosition -= forwardDir * moveSpeed;
			}

			if (bHoldingA)
			{
				cameraPosition -= rightDir * moveSpeed;
			}
			else if (bHoldingD)
			{
				cameraPosition += rightDir * moveSpeed;
			}

			if (bHolding1)
			{
				cameraPosition -= upDir * moveSpeed;
			}
			else if (bHolding2)
			{
				cameraPosition += upDir * moveSpeed;
			}

			binding.view = Gadget::Math::ViewMatrix(cameraPosition, cameraRotation);

			{
				auto commandBuffer = Gadget::GpuCommandBuffer(*window.GetGpuDevice(), window.GetGpuDepthTexture(), Gadget::Color(0.02f, 0.02f, 0.02f));

				commandBuffer.BindVertexUniform(0, binding);
				commandBuffer.BindVertexUniform(1, modelBinding);

				commandBuffer.BindFragmentUniform(0, materialBinding);
				commandBuffer.BindFragmentUniform(1, lightsBinding);
				commandBuffer.BindFragmentUniform(2, CameraViewBinding{ Gadget::Vector4F(cameraPosition, 1.0f) });

				commandBuffer.Draw(*graphicsPipeline, *modelVertexBuffer, *modelIndexBuffer);
			}

			return ShouldContinue() ? SDL_APP_CONTINUE : SDL_APP_SUCCESS;
		}

	private:
		CameraBinding binding;
		ModelBinding modelBinding;
		LightsBinding lightsBinding{};
		MaterialBinding materialBinding;

		Gadget::Vector3F cameraPosition = Gadget::Vector3F{ 0.0f, 0.5f, 5.0f };
		Gadget::QuaternionF cameraRotation;

		bool bHoldingW = false;
		bool bHoldingS = false;
		bool bHoldingA = false;
		bool bHoldingD = false;
		bool bHolding1 = false;
		bool bHolding2 = false;
		bool bHoldingLeft = false;
		bool bHoldingRight = false;
		bool bHoldingUp = false;
		bool bHoldingDown = false;

		std::optional<Gadget::GpuVertexBuffer> modelVertexBuffer;
		std::optional<Gadget::GpuIndexBuffer> modelIndexBuffer;
		std::optional<Gadget::GpuPipeline> graphicsPipeline;

		Gadget::DelegateHandle<void(int32_t, int32_t)> resizeHandle;
		Gadget::DelegateHandle<void(Gadget::ButtonId)> keyDownHandle;
		Gadget::DelegateHandle<void(Gadget::ButtonId)> keyUpHandle;
	};
}
