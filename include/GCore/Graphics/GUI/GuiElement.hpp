#pragma once

#include <concepts>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <vector>
#include <utility>

#include "GCore/ScreenCoordinate.hpp"
#include "GCore/Input/InputDefines.hpp"

namespace Gadget
{
	enum class GuiAnchor : uint8_t
	{
		TopLeft,
		TopCenter,
		TopRight,
		MiddleLeft,
		MiddleCenter,
		MiddleRight,
		BottomLeft,
		BottomCenter,
		BottomRight
	};

	struct GuiBounds
	{
		float x = 0.0f;
		float y = 0.0f;
		float width = -1.0f;
		float height = -1.0f;

		constexpr GuiBounds operator*(const ScreenCoordinate& pixelSize) const
		{
			return GuiBounds
			{
				.x = x * static_cast<float>(pixelSize.x),
				.y = y * static_cast<float>(pixelSize.y),
				.width = width * static_cast<float>(pixelSize.x),
				.height = height * static_cast<float>(pixelSize.y),
			};
		}
	};

	using ClickCallback = std::function<bool(ButtonId, double, double)>;

	class GuiElement
	{
	public:
		explicit GuiElement(GuiAnchor anchor, float w = 1.0f, float h = 1.0f, GuiElement* parent = nullptr);
		virtual ~GuiElement() = default;

		[[nodiscard]] GuiBounds CalculateBounds() const;
		[[nodiscard]] GuiBounds CalculatePixelBounds(const ScreenCoordinate& pixelSize) const;

		template <std::derived_from<GuiElement> T = GuiElement>
		T* AddSubElement(std::unique_ptr<T> element)
		{
			if (!element)
			{
				return nullptr;
			}

			auto* rawPtr = element.get();
			subElements.push_back(std::move(element));
			rawPtr->SetParent(this);
			return rawPtr;
		}

		template <std::derived_from<GuiElement> T = GuiElement, typename... Args>
		T* EmplaceSubElement(Args&&... args)
		{
			return AddSubElement(std::make_unique<T>(std::forward<Args>(args)...));
		}

		[[nodiscard]] const std::vector<std::unique_ptr<GuiElement>>& GetSubElements() const{ return subElements; }
		[[nodiscard]] std::vector<std::unique_ptr<GuiElement>>& GetSubElements(){ return subElements; }

		[[nodiscard]] GuiAnchor GetAnchor() const{ return anchor; }
		[[nodiscard]] float GetWidth() const{ return width; }
		[[nodiscard]] float GetHeight() const{ return height; }
		[[nodiscard]] GuiElement* GetParent() const{ return parent; }

		void SetAnchor(GuiAnchor a){ anchor = a; }
		void SetWidth(float w);
		void SetHeight(float h);
		void SetParent(GuiElement* p){ parent = p; }

		virtual bool OnClickDown(ButtonId button, double x, double y);
		virtual bool OnClickUp(ButtonId button, double x, double y);

		void SetOnClickDownCallback(ClickCallback func);
		void SetOnClickUpCallback(ClickCallback func);

		[[nodiscard]] bool IsPointInBounds(float x, float y) const;

	protected:
		std::vector<std::unique_ptr<GuiElement>> subElements;
		GuiElement* parent;
		ClickCallback onClickDownCallback;
		ClickCallback onClickUpCallback;
		float width;
		float height;
		GuiAnchor anchor;
	};

	class GuiCanvas : public GuiElement
	{
	public:
		GuiCanvas() : GuiElement(GuiAnchor::MiddleCenter, 1.0f, 1.0f, nullptr){}
		virtual ~GuiCanvas() override = default;
	};
}
