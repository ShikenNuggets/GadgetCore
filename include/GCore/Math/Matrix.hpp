#pragma once

#include "CoreMath.hpp"
#include "TMat2.hpp"
#include "TMat3.hpp"
#include "TMat4.hpp"

namespace Gadget
{
	using Matrix2 = TMat2<Math::GFloat>;
	using Matrix3 = TMat3<Math::GFloat>;
	using Matrix4 = TMat4<Math::GFloat>;

	using Matrix2F = TMat2<float>;
	using Matrix3F = TMat3<float>;
	using Matrix4F = TMat4<float>;

	using Matrix2D = TMat2<double>;
	using Matrix3D = TMat3<double>;
	using Matrix4D = TMat4<double>;
}
