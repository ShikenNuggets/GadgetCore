#pragma once

#include "Color.hpp"
#include "GCore/Math/Math.hpp"

namespace Gadget
{
	struct Vertex
	{
		explicit constexpr Vertex(const Gadget::Vector3F& pos = Gadget::Vector3F(0.0, 0.0, 0.0), const Gadget::Vector3F& normal_ = Gadget::Vector3F(0.0, 0.0, 1.0), const Gadget::Vector2F& texCoords_ = Gadget::Vector2F(0.0, 0.0))
			: position(pos.x, pos.y, pos.z)
			, normal(normal_.x, normal_.y, normal_.z)
			, texCoords(texCoords_.x, texCoords_.y)
		{}

		Vector3F position;
		Vector3F normal;
		Vector2F texCoords;
	};
}
