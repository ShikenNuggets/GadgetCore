#pragma once

#include "CoreMath.hpp"
#include "TVec2.hpp"
#include "TVec3.hpp"
#include "TVec4.hpp"

namespace Gadget
{
	using Vector2 = TVec2<Math::GFloat>;
	using Vector3 = TVec3<Math::GFloat>;
	using Vector4 = TVec4<Math::GFloat>;

	using Vector2F = TVec2<float>;
	using Vector3F = TVec3<float>;
	using Vector4F = TVec4<float>;

	using Vector2D = TVec2<double>;
	using Vector3D = TVec3<double>;
	using Vector4D = TVec4<double>;
}
