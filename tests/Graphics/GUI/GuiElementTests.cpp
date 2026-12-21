#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include <GCore/Graphics/GUI/GuiElement.hpp>
#include <GCore/Logger.hpp>

using namespace Gadget;
using Catch::Approx;

namespace
{
	struct ScopedLoggerReset
	{
		ScopedLoggerReset() = default;

		~ScopedLoggerReset()
		{
			Logger::Init({});
		}

		ScopedLoggerReset(const ScopedLoggerReset&) = delete;
		ScopedLoggerReset(ScopedLoggerReset&&) = delete;
		ScopedLoggerReset& operator=(const ScopedLoggerReset&) = delete;
		ScopedLoggerReset& operator=(ScopedLoggerReset&&) = delete;
	};
}

TEST_CASE("GuiElement::GuiElement", "[gui_element_constructor]")
{
	SECTION("Initializes default and explicit properties")
	{
		const auto defaultElement = GuiElement(GuiAnchor::MiddleCenter);
		REQUIRE(defaultElement.GetAnchor() == GuiAnchor::MiddleCenter);
		REQUIRE(defaultElement.GetWidth() == 1.0f);
		REQUIRE(defaultElement.GetHeight() == 1.0f);
		REQUIRE(defaultElement.GetSubElements().empty());

		const auto element = GuiElement(GuiAnchor::TopLeft, 0.5f, 0.8f);
		REQUIRE(element.GetAnchor() == GuiAnchor::TopLeft);
		REQUIRE(element.GetWidth() == Approx(0.5f));
		REQUIRE(element.GetHeight() == Approx(0.8f));
		REQUIRE(element.GetSubElements().empty());
	}

#ifdef GADGET_BUILD_NO_ASSERT
	SECTION("Rejects out-of-range and NaN dimensions when assertions log and throw")
	{
		const ScopedLoggerReset loggerReset;
		Logger::Init([](Logger::Severity, const std::string&) {});

		const float nan = std::numeric_limits<float>::quiet_NaN();
		REQUIRE_THROWS_AS(GuiElement(GuiAnchor::TopLeft, -0.1f, 0.5f), std::runtime_error);
		REQUIRE_THROWS_AS(GuiElement(GuiAnchor::TopLeft, 1.1f, 0.5f), std::runtime_error);
		REQUIRE_THROWS_AS(GuiElement(GuiAnchor::TopLeft, nan, 0.5f), std::runtime_error);
		REQUIRE_THROWS_AS(GuiElement(GuiAnchor::TopLeft, 0.5f, -0.1f), std::runtime_error);
		REQUIRE_THROWS_AS(GuiElement(GuiAnchor::TopLeft, 0.5f, 1.1f), std::runtime_error);
		REQUIRE_THROWS_AS(GuiElement(GuiAnchor::TopLeft, 0.5f, nan), std::runtime_error);
	}
#endif
}

TEST_CASE("GuiElement::CalculateBounds", "[gui_element_calculate_bounds]")
{
	SECTION("Computes exact normalized bounds for all nine anchors")
	{
		struct AnchorCase
		{
			GuiAnchor anchor;
			float expectedX;
			float expectedY;
		};

		constexpr float w = 0.2f;
		constexpr float h = 0.4f;
		const std::vector<AnchorCase> cases = {
			{ .anchor = GuiAnchor::TopLeft, .expectedX = 0.0f, .expectedY = 0.0f },
			{ .anchor = GuiAnchor::TopCenter, .expectedX = 0.4f, .expectedY = 0.0f },
			{ .anchor = GuiAnchor::TopRight, .expectedX = 0.8f, .expectedY = 0.0f },
			{ .anchor = GuiAnchor::MiddleLeft, .expectedX = 0.0f, .expectedY = 0.3f },
			{ .anchor = GuiAnchor::MiddleCenter, .expectedX = 0.4f, .expectedY = 0.3f },
			{ .anchor = GuiAnchor::MiddleRight, .expectedX = 0.8f, .expectedY = 0.3f },
			{ .anchor = GuiAnchor::BottomLeft, .expectedX = 0.0f, .expectedY = 0.6f },
			{ .anchor = GuiAnchor::BottomCenter, .expectedX = 0.4f, .expectedY = 0.6f },
			{ .anchor = GuiAnchor::BottomRight, .expectedX = 0.8f, .expectedY = 0.6f },
		};

		for (const auto& tc : cases)
		{
			const auto bounds = GuiElement(tc.anchor, w, h).CalculateBounds();
			REQUIRE(bounds.x == Approx(tc.expectedX));
			REQUIRE(bounds.y == Approx(tc.expectedY));
			REQUIRE(bounds.width == Approx(w));
			REQUIRE(bounds.height == Approx(h));
		}
	}

	SECTION("Computes nested parent-relative bounds through multiple levels")
	{
		auto canvas = GuiCanvas();
		const auto canvasBounds = canvas.CalculateBounds();
		REQUIRE(canvasBounds.x == Approx(0.0f));
		REQUIRE(canvasBounds.y == Approx(0.0f));
		REQUIRE(canvasBounds.width == Approx(1.0f));
		REQUIRE(canvasBounds.height == Approx(1.0f));

		auto* panel = canvas.EmplaceSubElement(GuiAnchor::BottomRight, 0.5f, 0.5f);
		const auto panelBounds = panel->CalculateBounds();
		REQUIRE(panelBounds.x == Approx(0.5f));
		REQUIRE(panelBounds.y == Approx(0.5f));
		REQUIRE(panelBounds.width == Approx(0.5f));
		REQUIRE(panelBounds.height == Approx(0.5f));

		auto* button = panel->EmplaceSubElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f);
		const auto buttonBounds = button->CalculateBounds();
		REQUIRE(buttonBounds.x == Approx(0.625f));
		REQUIRE(buttonBounds.y == Approx(0.625f));
		REQUIRE(buttonBounds.width == Approx(0.25f));
		REQUIRE(buttonBounds.height == Approx(0.25f));
	}
}

TEST_CASE("GuiElement::IsPointInBounds", "[gui_element_is_point_in_bounds]")
{
	const auto element = GuiElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f); // [0.25, 0.75] x [0.25, 0.75]

	SECTION("Returns true inside and on all four edges")
	{
		REQUIRE(element.IsPointInBounds(0.5f, 0.5f));
		REQUIRE(element.IsPointInBounds(0.25f, 0.25f));
		REQUIRE(element.IsPointInBounds(0.75f, 0.25f));
		REQUIRE(element.IsPointInBounds(0.25f, 0.75f));
		REQUIRE(element.IsPointInBounds(0.75f, 0.75f));
	}

	SECTION("Returns false outside each edge")
	{
		REQUIRE_FALSE(element.IsPointInBounds(0.249f, 0.5f));
		REQUIRE_FALSE(element.IsPointInBounds(0.751f, 0.5f));
		REQUIRE_FALSE(element.IsPointInBounds(0.5f, 0.249f));
		REQUIRE_FALSE(element.IsPointInBounds(0.5f, 0.751f));
	}
}

TEST_CASE("GuiElement::CalculatePixelBounds", "[gui_element_calculate_pixel_bounds]")
{
	const auto pixelSize = ScreenCoordinate(1000, 1000);
	const auto topLeftElement = GuiElement(GuiAnchor::TopLeft, 0.5f, 0.5f);
	const auto topLeftBounds = topLeftElement.CalculatePixelBounds(pixelSize);
	REQUIRE(topLeftBounds.x == Approx(0.0f));
	REQUIRE(topLeftBounds.y == Approx(0.0f));
	REQUIRE(topLeftBounds.width == Approx(500.0f));
	REQUIRE(topLeftBounds.height == Approx(500.0f));

	const auto middleCenterElement = GuiElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f);
	const auto middleCenterBounds = middleCenterElement.CalculatePixelBounds(pixelSize);
	REQUIRE(middleCenterBounds.x == Approx(250.0f));
	REQUIRE(middleCenterBounds.y == Approx(250.0f));
	REQUIRE(middleCenterBounds.width == Approx(500.0f));
	REQUIRE(middleCenterBounds.height == Approx(500.0f));
}

TEST_CASE("GuiElement::AddSubElement", "[gui_element_add_sub_element]")
{
	auto element = GuiElement(GuiAnchor::TopLeft, 0.5f, 0.5f);
	REQUIRE(element.GetSubElements().empty());

	SECTION("Takes ownership and assigns parent to this")
	{
		auto subElement = std::make_unique<GuiElement>(GuiAnchor::TopCenter, 0.3f, 0.3f);
		auto* rawSubElement = subElement.get();
		auto* addedElement = element.AddSubElement(std::move(subElement));
		REQUIRE(element.GetSubElements().size() == 1);
		REQUIRE(element.GetSubElements()[0].get() == rawSubElement);
		REQUIRE(addedElement == rawSubElement);
		REQUIRE(addedElement->GetParent() == &element);
	}

	SECTION("Ignores nullptr unique_ptr")
	{
		auto* addedElement = element.AddSubElement(std::unique_ptr<GuiElement>{});
		REQUIRE(addedElement == nullptr);
		REQUIRE(element.GetSubElements().empty());
	}
}

TEST_CASE("GuiElement::EmplaceSubElement", "[gui_element_emplace_sub_element]")
{
	auto element = GuiElement(GuiAnchor::TopLeft, 0.5f, 0.5f);
	REQUIRE(element.GetSubElements().empty());

	auto* subElement = element.EmplaceSubElement<GuiElement>(GuiAnchor::TopCenter, 0.3f, 0.3f);
	REQUIRE(element.GetSubElements().size() == 1);
	REQUIRE(element.GetSubElements()[0].get() == subElement);
	REQUIRE(subElement->GetParent() == &element);
}

TEST_CASE("GuiElement::SetAnchor", "[gui_element_set_anchor]")
{
	auto element = GuiElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f);
	REQUIRE(element.GetAnchor() == GuiAnchor::MiddleCenter);
	element.SetAnchor(GuiAnchor::BottomRight);
	REQUIRE(element.GetAnchor() == GuiAnchor::BottomRight);
}

TEST_CASE("GuiElement::SetWidth", "[gui_element_set_width]")
{
	auto element = GuiElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f);
	REQUIRE(element.GetWidth() == Approx(0.5f));
	element.SetWidth(0.8f);
	REQUIRE(element.GetWidth() == Approx(0.8f));

#ifdef GADGET_BUILD_NO_ASSERT
	SECTION("Rejects out-of-range and NaN widths when assertions log and throw")
	{
		const ScopedLoggerReset loggerReset;
		Logger::Init([](Logger::Severity, const std::string&) {});

		REQUIRE_THROWS_AS(element.SetWidth(-0.1f), std::runtime_error);
		REQUIRE_THROWS_AS(element.SetWidth(1.1f), std::runtime_error);
		REQUIRE_THROWS_AS(element.SetWidth(std::numeric_limits<float>::quiet_NaN()), std::runtime_error);
		REQUIRE(element.GetWidth() == Approx(0.8f));
	}
#endif
}

TEST_CASE("GuiElement::SetHeight", "[gui_element_set_height]")
{
	auto element = GuiElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f);
	REQUIRE(element.GetHeight() == Approx(0.5f));
	element.SetHeight(0.8f);
	REQUIRE(element.GetHeight() == Approx(0.8f));

#ifdef GADGET_BUILD_NO_ASSERT
	SECTION("Rejects out-of-range and NaN heights when assertions log and throw")
	{
		const ScopedLoggerReset loggerReset;
		Logger::Init([](Logger::Severity, const std::string&) {});

		REQUIRE_THROWS_AS(element.SetHeight(-0.1f), std::runtime_error);
		REQUIRE_THROWS_AS(element.SetHeight(1.1f), std::runtime_error);
		REQUIRE_THROWS_AS(element.SetHeight(std::numeric_limits<float>::quiet_NaN()), std::runtime_error);
		REQUIRE(element.GetHeight() == Approx(0.8f));
	}
#endif
}

TEST_CASE("GuiElement::SetParent", "[gui_element_set_parent]")
{
	SECTION("Sets valid parent and clears back to nullptr")
	{
		auto parentElement = GuiElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f);
		auto childElement = GuiElement(GuiAnchor::TopLeft, 0.3f, 0.3f);
		REQUIRE(childElement.GetParent() == nullptr);
		childElement.SetParent(&parentElement);
		REQUIRE(childElement.GetParent() == &parentElement);
		childElement.SetParent(nullptr);
		REQUIRE(childElement.GetParent() == nullptr);
	}

	SECTION("Rejects self-parenting and preserves existing parent")
	{
		const ScopedLoggerReset loggerReset;
		std::vector<Logger::Severity> severities;
		Logger::Init([&](Logger::Severity severity, const std::string&)
		{
			severities.push_back(severity);
		});

		auto parentElement = GuiElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f);
		auto childElement = GuiElement(GuiAnchor::TopLeft, 0.3f, 0.3f, &parentElement);
		childElement.SetParent(&childElement);
		REQUIRE(childElement.GetParent() == &parentElement);

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(severities.size() == 1);
		REQUIRE(severities.at(0) == Logger::Severity::Error);
	#else
		REQUIRE(severities.empty());
	#endif
	}

	SECTION("Rejects direct and transitive descendant cycles")
	{
		const ScopedLoggerReset loggerReset;
		std::vector<Logger::Severity> severities;
		Logger::Init([&](Logger::Severity severity, const std::string&)
		{
			severities.push_back(severity);
		});

		auto root = GuiElement(GuiAnchor::MiddleCenter, 1.0f, 1.0f);
		auto grandparent = GuiElement(GuiAnchor::TopLeft, 0.8f, 0.8f, &root);
		auto parent = GuiElement(GuiAnchor::TopLeft, 0.5f, 0.5f, &grandparent);
		auto child = GuiElement(GuiAnchor::TopLeft, 0.3f, 0.3f, &parent);

		parent.SetParent(&child);
		REQUIRE(parent.GetParent() == &grandparent);

		grandparent.SetParent(&child);
		REQUIRE(grandparent.GetParent() == &root);

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(severities.size() == 2);
		REQUIRE(severities.at(0) == Logger::Severity::Error);
		REQUIRE(severities.at(1) == Logger::Severity::Error);
	#else
		REQUIRE(severities.empty());
	#endif
	}
}

TEST_CASE("GuiElement::OnClickDown", "[gui_element_on_click_down]")
{
	SECTION("Returns false outside bounds or when no callback is set")
	{
		auto element = GuiElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f);
		REQUIRE_FALSE(element.OnClickDown(ButtonId::Mouse_Left, 0.5, 0.5));

		bool called = false;
		element.SetOnClickDownCallback([&](ButtonId, double, double)
		{
			called = true;
			return true;
		});

		REQUIRE_FALSE(element.OnClickDown(ButtonId::Mouse_Left, 0.1, 0.5));
		REQUIRE_FALSE(called);
	}

	SECTION("Forwards button and coordinates to callback and does not trigger OnClickUp")
	{
		auto element = GuiElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f);
		ButtonId receivedButton = ButtonId::None;
		double receivedX = -1.0;
		double receivedY = -1.0;
		bool upCalled = false;

		element.SetOnClickDownCallback([&](ButtonId button, double x, double y)
		{
			receivedButton = button;
			receivedX = x;
			receivedY = y;
			return true;
		});
		element.SetOnClickUpCallback([&](ButtonId, double, double)
		{
			upCalled = true;
			return true;
		});

		REQUIRE(element.OnClickDown(ButtonId::Mouse_Right, 0.4, 0.6));
		REQUIRE(receivedButton == ButtonId::Mouse_Right);
		REQUIRE(receivedX == Approx(0.4));
		REQUIRE(receivedY == Approx(0.6));
		REQUIRE_FALSE(upCalled);
	}

	SECTION("Dispatches top-most overlapping child first and bubbles when declined")
	{
		auto canvas = GuiCanvas();
		std::vector<std::string> hitOrder;
		bool consumeTop = true;
		bool consumeBottom = true;

		canvas.SetOnClickDownCallback([&](ButtonId, double, double)
		{
			hitOrder.emplace_back("canvas");
			return true;
		});

		auto* bottom = canvas.EmplaceSubElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f);
		bottom->SetOnClickDownCallback([&](ButtonId, double, double)
		{
			hitOrder.emplace_back("bottom");
			return consumeBottom;
		});

		auto* top = canvas.EmplaceSubElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f);
		top->SetOnClickDownCallback([&](ButtonId, double, double)
		{
			hitOrder.emplace_back("top");
			return consumeTop;
		});

		REQUIRE(canvas.OnClickDown(ButtonId::Mouse_Left, 0.5, 0.5));
		REQUIRE(hitOrder == std::vector<std::string>{ "top" });

		hitOrder.clear();
		consumeTop = false;
		REQUIRE(canvas.OnClickDown(ButtonId::Mouse_Left, 0.5, 0.5));
		REQUIRE(hitOrder == std::vector<std::string>{ "top", "bottom" });

		hitOrder.clear();
		consumeBottom = false;
		REQUIRE(canvas.OnClickDown(ButtonId::Mouse_Left, 0.5, 0.5));
		REQUIRE(hitOrder == std::vector<std::string>{ "top", "bottom", "canvas" });
	}
}

TEST_CASE("GuiElement::OnClickUp", "[gui_element_on_click_up]")
{
	SECTION("Returns false outside bounds or when no callback is set")
	{
		auto element = GuiElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f);
		REQUIRE_FALSE(element.OnClickUp(ButtonId::Mouse_Left, 0.5, 0.5));

		bool called = false;
		element.SetOnClickUpCallback([&](ButtonId, double, double)
		{
			called = true;
			return true;
		});

		REQUIRE_FALSE(element.OnClickUp(ButtonId::Mouse_Left, 0.9, 0.5));
		REQUIRE_FALSE(called);
	}

	SECTION("Dispatches top-most overlapping child first and bubbles when declined")
	{
		auto canvas = GuiCanvas();
		std::vector<std::string> hitOrder;
		bool downCalled = false;
		bool consumeTop = true;

		canvas.SetOnClickDownCallback([&](ButtonId, double, double)
		{
			downCalled = true;
			return true;
		});
		canvas.SetOnClickUpCallback([&](ButtonId, double, double)
		{
			hitOrder.emplace_back("canvas");
			return true;
		});

		auto* bottom = canvas.EmplaceSubElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f);
		bottom->SetOnClickUpCallback([&](ButtonId, double, double)
		{
			hitOrder.emplace_back("bottom");
			return false;
		});

		auto* top = canvas.EmplaceSubElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f);
		top->SetOnClickUpCallback([&](ButtonId, double, double)
		{
			hitOrder.emplace_back("top");
			return consumeTop;
		});

		REQUIRE(canvas.OnClickUp(ButtonId::Mouse_Left, 0.5, 0.5));
		REQUIRE(hitOrder == std::vector<std::string>{ "top" });
		REQUIRE_FALSE(downCalled);

		hitOrder.clear();
		consumeTop = false;
		REQUIRE(canvas.OnClickUp(ButtonId::Mouse_Left, 0.5, 0.5));
		REQUIRE(hitOrder == std::vector<std::string>{ "top", "bottom", "canvas" });
		REQUIRE_FALSE(downCalled);
	}
}
