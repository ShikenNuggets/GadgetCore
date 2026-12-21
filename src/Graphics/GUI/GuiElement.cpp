#include "GCore/Graphics/GUI/GuiElement.hpp"

#include <ranges>

#include "GCore/Assert.hpp"
#include "GCore/Math/Math.hpp"

using namespace Gadget;

GuiElement::GuiElement(GuiAnchor anchor, float w, float h, GuiElement* parent)
	: parent(parent)
	, width(Math::Clamp(0.0f, 1.0f, w))
	, height(Math::Clamp(0.0f, 1.0f, h))
	, anchor(anchor)
{
	GADGET_ASSERT(Math::IsValidNumber(w), "GuiElement width must be a valid number");
	GADGET_ASSERT(w >= 0.0f && w <= 1.0f, "GuiElement width must be between 0 and 1");

	GADGET_ASSERT(Math::IsValidNumber(h), "GuiElement height must be a valid number");
	GADGET_ASSERT(h >= 0.0f && h <= 1.0f, "GuiElement height must be between 0 and 1");
}

GuiBounds GuiElement::CalculateBounds() const
{
	const auto parentBounds = (parent != nullptr) ? parent->CalculateBounds() : GuiBounds{ .x = 0.0f, .y = 0.0f, .width = 1.0f, .height = 1.0f };

	auto finalBounds = GuiBounds{ .x = 0.0f, .y = 0.0f, .width = parentBounds.width * width, .height = parentBounds.height * height };

	// X alignment
	switch (anchor)
	{
		case GuiAnchor::TopLeft: [[fallthrough]];
		case GuiAnchor::MiddleLeft: [[fallthrough]];
		case GuiAnchor::BottomLeft:
			finalBounds.x = parentBounds.x;
			break;
		case GuiAnchor::TopCenter: [[fallthrough]];
		case GuiAnchor::MiddleCenter: [[fallthrough]];
		case GuiAnchor::BottomCenter:
			finalBounds.x = parentBounds.x + ((parentBounds.width - finalBounds.width) * 0.5f);
			break;
		case GuiAnchor::TopRight: [[fallthrough]];
		case GuiAnchor::MiddleRight: [[fallthrough]];
		case GuiAnchor::BottomRight:
			finalBounds.x = parentBounds.x + parentBounds.width - finalBounds.width;
			break;
	}

	// Y alignment
	switch (anchor)
	{
		case GuiAnchor::TopLeft: [[fallthrough]];
		case GuiAnchor::TopCenter: [[fallthrough]];
		case GuiAnchor::TopRight:
			finalBounds.y = parentBounds.y;
			break;
		case GuiAnchor::MiddleLeft: [[fallthrough]];
		case GuiAnchor::MiddleCenter: [[fallthrough]];
		case GuiAnchor::MiddleRight:
			finalBounds.y = parentBounds.y + ((parentBounds.height - finalBounds.height) * 0.5f);
			break;
		case GuiAnchor::BottomLeft: [[fallthrough]];
		case GuiAnchor::BottomCenter: [[fallthrough]];
		case GuiAnchor::BottomRight:
			finalBounds.y = parentBounds.y + parentBounds.height - finalBounds.height;
			break;
	}

	return finalBounds;
}

GuiBounds GuiElement::CalculatePixelBounds(const ScreenCoordinate& pixelSize) const
{
	return CalculateBounds() * pixelSize;
}

void GuiElement::SetWidth(float w)
{
	GADGET_ASSERT(Math::IsValidNumber(w), "GuiElement width must be a valid number");
	GADGET_ASSERT(w >= 0.0f && w <= 1.0f, "GuiElement width must be between 0 and 1");
	width = Math::Clamp(0.0f, 1.0f, w);
}

void GuiElement::SetHeight(float h)
{
	GADGET_ASSERT(Math::IsValidNumber(h), "GuiElement height must be a valid number");
	GADGET_ASSERT(h >= 0.0f && h <= 1.0f, "GuiElement height must be between 0 and 1");
	height = Math::Clamp(0.0f, 1.0f, h);
}

void GuiElement::SetParent(GuiElement* newParent)
{
	if (newParent == this)
	{
		GADGET_LOG_ERROR("Tried to set a GuiElement's parent to itself!");
		return;
	}

	for (const auto* ancestor = newParent; ancestor != nullptr; ancestor = ancestor->parent)
	{
		if (ancestor == this)
		{
			GADGET_LOG_ERROR("Tried to set a GuiElement's parent to one of its descendants, which would create a cycle!");
			return;
		}
	}

	parent = newParent;
}

bool GuiElement::OnClickDown(ButtonId button, double x, double y)
{
	if (!IsPointInBounds(static_cast<float>(x), static_cast<float>(y)))
	{
		return false;
	}

	for (const auto& subElement : std::views::reverse(subElements))
	{
		GADGET_BASIC_ASSERT(subElement != nullptr);
		if (subElement == nullptr)
		{
			continue;
		}

		if (subElement->OnClickDown(button, x, y))
		{
			return true; // Sub-element received the input
		}
	}

	if (!onClickDownCallback)
	{
		return false;
	}

	return onClickDownCallback(button, x, y);
}

bool GuiElement::OnClickUp(ButtonId button, double x, double y)
{
	if (!IsPointInBounds(static_cast<float>(x), static_cast<float>(y)))
	{
		return false;
	}

	for (const auto& subElement : std::views::reverse(subElements))
	{
		GADGET_BASIC_ASSERT(subElement != nullptr);
		if (subElement == nullptr)
		{
			continue;
		}

		if (subElement->OnClickUp(button, x, y))
		{
			return true; // Sub-element received and handled the input
		}
	}

	if (!onClickUpCallback)
	{
		return false;
	}

	return onClickUpCallback(button, x, y);
}

void GuiElement::SetOnClickDownCallback(ClickCallback func)
{
	onClickDownCallback = std::move(func);
}

void GuiElement::SetOnClickUpCallback(ClickCallback func)
{
	onClickUpCallback = std::move(func);
}

bool GuiElement::IsPointInBounds(float x, float y) const
{
	const auto bounds = CalculateBounds();
	return (x >= bounds.x && x <= bounds.x + bounds.width) && (y >= bounds.y && y <= bounds.y + bounds.height);
}
