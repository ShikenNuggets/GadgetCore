#pragma once

#include "Color.hpp"
#include "GCore/Math/Math.hpp"

namespace Gadget
{
	struct Vertex
	{
		explicit constexpr Vertex(const Gadget::Vector3& pos = Gadget::Vector3(0.0, 0.0, 0.0), const Gadget::Vector3& normal_ = Gadget::Vector3(0.0, 0.0, 1.0), const Gadget::Vector2& texCoords_ = Gadget::Vector2(0.0, 0.0))
			: position(static_cast<float>(pos.x), static_cast<float>(pos.y), static_cast<float>(pos.z))
			, normal(static_cast<float>(normal_.x), static_cast<float>(normal_.y), static_cast<float>(normal_.z))
			, texCoords(static_cast<float>(texCoords_.x), static_cast<float>(texCoords_.y))
		{}

		TVec3<float> position;
		TVec3<float> normal;
		TVec2<float> texCoords;
	};
}
