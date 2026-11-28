#include <GCore/FileSystem.hpp>
#include <GCore/Logger.hpp>
#include <GCore/Window.hpp>

#include <GCore/Graphics/MeshLoader.hpp>
#include <GCore/Graphics/Vertex.hpp>
#include <GCore/Graphics/GPU/GpuBuffer.hpp>
#include <GCore/Graphics/GPU/GpuCommandBuffer.hpp>
#include <GCore/Graphics/GPU/GpuDevice.hpp>
#include <GCore/Graphics/GPU/GpuPipeline.hpp>
#include <GCore/Math/Math.hpp>

namespace GadgetCoreDemos
{
	struct alignas(16) CameraBinding
	{
		Gadget::TMat4<float> projection;
		Gadget::TMat4<float> view;
	};

	struct alignas(16) ModelBinding
	{
		Gadget::TMat4<float> modelMatrix;
		Gadget::TMat4<float> normalMatrix;
	};

	struct alignas(16) PointLightBinding
	{
		Gadget::TVec4<float> position;
		Gadget::TVec4<float> color;
		float constant;
		float linear;
		float quadratic;
	};

	struct alignas(16) SpotLightBinding
	{
		Gadget::TVec4<float> position;
		Gadget::TVec4<float> direction;
		float cutOff;
		float outerCutoff;
		Gadget::TVec4<float> color;
		float constant;
		float linear;
		float quadratic;
	};

	struct alignas(16) DirectionalLightBinding
	{
		Gadget::TVec4<float> direction;
		Gadget::TVec4<float> color;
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
		Gadget::TVec4<float> viewPos;
	};

	struct alignas(16) MaterialBinding
	{
		Gadget::TVec4<float> color;
	};

	int Demo3()
	{
		Gadget::Logger::SimpleInit(Gadget::Logger::Mode::StdOut, Gadget::Logger::Severity::Verbose, {});

		auto window = Gadget::Window(800, 600, Gadget::RenderAPI::SDLGPU, "Demo3");

		bool shouldContinue = true;
		auto quitHandle = window.EventHandler().OnQuitRequested.Add([&]()
		{
			GADGET_LOG_INFO("Application exit requested by window");
			shouldContinue = false;
		});

		CameraBinding binding;
		binding.projection = Gadget::TMat4<float>::PerspectiveGPU(45.0f, static_cast<float>(window.GetWidth()) / window.GetHeight(), 0.001f, 10'000.0f);
		binding.view = Gadget::TMat4<float>::Identity();

		auto resizeHandle = window.EventHandler().OnWindowResized.Add([&](int32_t width, int32_t height)
		{
			GADGET_LOG_INFO("Window resized to {}x{}", width, height);
			binding.projection = Gadget::TMat4<float>::PerspectiveGPU(45.0f, static_cast<float>(width) / static_cast<float>(height), 0.001f, 10'000.0f);
		});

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
		auto keyDownHandle = window.EventHandler().OnButtonDown.Add([&](Gadget::ButtonId buttonId)
		{
			switch (buttonId)
			{
				case Gadget::ButtonId::Keyboard_Escape:
					GADGET_LOG_INFO("Escape pressed, exiting");
					shouldContinue = false;
					break;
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
		});

		auto keyUpHandle = window.EventHandler().OnButtonUp.Add([&](Gadget::ButtonId buttonId)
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
		});

		const auto modelData = Gadget::MeshLoader::LoadMeshFromFile("Assets/Models/Monkey.obj");

		auto* gpuDevice = window.GetGpuDevice()->GetDevice();

		auto modelVertexBuffer = Gadget::GpuVertexBuffer(*window.GetGpuDevice(), modelData.meshes[0].vertices);
		auto modelIndexBuffer = Gadget::GpuIndexBuffer(*window.GetGpuDevice(), modelData.meshes[0].indices);

		auto graphicsPipeline = Gadget::GpuPipeline(*window.GetGpuDevice(), "Shaders/bin/StandardVertex.spv", "Shaders/bin/StandardFragment.spv", 2, 3);

		ModelBinding modelBinding;
		modelBinding.modelMatrix = Gadget::TMat4<float>::Identity();
		modelBinding.normalMatrix = Gadget::TMat4<float>::Identity();

		LightsBinding lightsBinding{};
		lightsBinding.directionalLights[0] = DirectionalLightBinding{ Gadget::TVec4<float>(-1.0f, -1.0f, -1.0f, 0.0f).Normal(), Gadget::TVec4<float>(1.0f, 1.0f, 1.0f, 1.0f) };
		lightsBinding.numDirLights = 1;

		MaterialBinding materialBinding;
		materialBinding.color = Gadget::TVec4<float>(1.0f, 1.0f, 1.0f, 1.0f);

		Gadget::TVec3<float> cameraPosition = Gadget::TVec3<float>{ 0.0f, 0.5f, 5.0f };
		Gadget::TQuat<float> cameraRotation;

		while (shouldContinue)
		{
			window.HandleEvents();

			static constexpr auto rotateSpeed = 0.25f;
			if (bHoldingLeft)
			{
				cameraRotation *= Gadget::Math::ToQuaternion(Gadget::TEuler<float>(0.0f, rotateSpeed, 0.0f));
			}
			else if (bHoldingRight)
			{
				cameraRotation *= Gadget::Math::ToQuaternion(Gadget::TEuler<float>(0.0f, -rotateSpeed, 0.0f));
			}

			if (bHoldingUp)
			{
				cameraRotation *= Gadget::Math::ToQuaternion(Gadget::TEuler<float>(rotateSpeed, 0.0f, 0.0f));
			}
			else if (bHoldingDown)
			{
				cameraRotation *= Gadget::Math::ToQuaternion(Gadget::TEuler<float>(-rotateSpeed, 0.0f, 0.0f));
			}

			auto asEuler = Gadget::Math::ToEuler(cameraRotation);
			asEuler.z = 0.0f; // Lock roll
			cameraRotation = Gadget::Math::ToQuaternion(asEuler);

			const auto forwardDir = cameraRotation * Gadget::TVec3<float>::Forward();
			const auto rightDir = cameraRotation * Gadget::TVec3<float>::Right();
			const auto upDir = Gadget::TVec3<float>::Up();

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

				commandBuffer.BindVertexUniform(graphicsPipeline, 0, binding);
				commandBuffer.BindVertexUniform(graphicsPipeline, 1, modelBinding);
				
				commandBuffer.BindFragmentUniform(graphicsPipeline, 0, materialBinding);
				commandBuffer.BindFragmentUniform(graphicsPipeline, 1, lightsBinding);
				commandBuffer.BindFragmentUniform(graphicsPipeline, 2, CameraViewBinding{ Gadget::TVec4<float>(cameraPosition, 1.0f) });

				commandBuffer.Draw(graphicsPipeline, modelVertexBuffer, modelIndexBuffer);
			}

			window.UpdateWindowSurface();
		}

		return 0;
	}
}
