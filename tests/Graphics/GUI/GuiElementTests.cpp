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
}

TEST_CASE("GuiElement::SetHeight", "[gui_element_set_height]")
{
	auto element = GuiElement(GuiAnchor::MiddleCenter, 0.5f, 0.5f);
	REQUIRE(element.GetHeight() == Approx(0.5f));
	element.SetHeight(0.8f);
	REQUIRE(element.GetHeight() == Approx(0.8f));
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
