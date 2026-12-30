#pragma once

#include <optional>
#include <string>

#include "GCore/CoreDefines.hpp"

namespace Gadget::Clipboard
{
	[[nodiscard]] bool HasText();
	[[nodiscard]] std::optional<std::string> GetText();
	ErrorCode SetText(const std::string& text);
}
