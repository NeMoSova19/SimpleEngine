#include <Engine/Core/Color.hpp>



HSVA::HSVA(float h, float s, float v, float a) :
	h(h),
	s(s),
	v(v),
	a(a)
{}

RGBA HSVA::Convert2RGBA() const
{
	const float H = h * 360.0f;

	float c = v * s;
	float x = c * (1 - fabs(fmod(H / 60.0f, 2) - 1));
	float m = v - c;

	float r, g, b;
	if (H < 60)
		r = c, g = x, b = 0;
	else if (H < 120)
		r = x, g = c, b = 0;
	else if (H < 180)
		r = 0, g = c, b = x;
	else if (H < 240)
		r = 0, g = x, b = c;
	else if (H < 300)
		r = x, g = 0, b = c;
	else
		r = c, g = 0, b = x;

	return RGBA(r + m, g + m, b + m, a);


	//uint8_t H = (h / 60) % 6;
	//uint16_t V = (uint16_t)v;
	//uint16_t V1 = (100 - s) * V / 100; // Vmin
	//uint16_t Va = (V - V1) * (h % 60) / 60;
	//uint16_t V2 = V1 + Va; // Vinc
	//uint16_t V3 = V - Va; // Vdec

	//V = V * 255 / 100;
	//V1 = V1 * 255 / 100;
	//V2 = V2 * 255 / 100;
	//V3 = V3 * 255 / 100;

	//switch (H)
	//{
	//case 0:
	//	return RGBA((uint8_t)V, (uint8_t)V2, (uint8_t)V1, a);
	//	break;
	//case 1:
	//	return RGBA((uint8_t)V3, (uint8_t)V, (uint8_t)V1, a);
	//	break;
	//case 2:
	//	return RGBA((uint8_t)V1, (uint8_t)V, (uint8_t)V2, a);
	//	break;
	//case 3:
	//	return RGBA((uint8_t)V1, (uint8_t)V3, (uint8_t)V, a);
	//	break;
	//case 4:
	//	return RGBA((uint8_t)V2, (uint8_t)V1, (uint8_t)V, a);
	//	break;
	//case 5:
	//	return RGBA((uint8_t)V, (uint8_t)V1, (uint8_t)V3, a);
	//	break;
	//}
	//return RGBA(0, 0, 0, 255);

}

std::string HSVA::ToString() const
{
	return std::format("HSVA = [{:.2f}, {:.2f}, {:.2f}, {:.2f}]", h, s, v, a);
}

HSVA::operator RGBA() const
{
	return Convert2RGBA();
}




RGBA::RGBA(float r, float g, float b, float a) :
	RGBA_(r, g, b, a)
{}

HSVA RGBA::Convert2HSVA() const
{
	float maxVal = fmaxf(r, fmaxf(g, b));
	float minVal = fminf(r, fminf(g, b));
	float delta = maxVal - minVal;

	float h = 0.0f, s = 0.0f, v = maxVal;

	if (delta > 0.00001f)
	{
		s = delta / maxVal;

		if (maxVal == r)
			h = 60.0f * fmod((g - b) / delta, 6);
		else if (maxVal == g)
			h = 60.0f * ((b - r) / delta + 2);
		else
			h = 60.0f * ((r - g) / delta + 4);

		if (h < 0.0f)
			h += 360.0f;
	}

	return HSVA(h/360.f, s, v, a);


	/*auto [min, max] = std::minmax({ r, g, b });

	float R, G, B, S, V; uint16_t H;
	R = r;
	G = g;
	B = b;
	auto [MIN, MAX] = std::minmax({ R, G, B });

	if (max == 0) S = 0;
	else S = 1.f - MIN / MAX;

	V = MAX;

	S *= 100;
	V *= 100;

	if (max == min) {
		return HSVA(0, (uint8_t)S, (uint8_t)V, a);
	}

	if (max == r && g>=b) {
		H = 60 * (G - B) / (MAX - MIN);
	}
	else if (max == r && g < b) {
		H = 60 * (G - B) / (MAX - MIN) + 360;
	}
	else if (max == g) {
		H = 60 * (B - R) / (MAX - MIN) + 120;
	}
	else {
		H = 60 * (R - G) / (MAX - MIN) + 240;
	}

	return HSVA(H, (uint8_t)S, (uint8_t)V, a);*/
}

std::string RGBA::ToString() const
{
	return std::format("RGBA = [{:.2f}, {:.2f}, {:.2f}, {:.2f}]", r, g, b, a);
}

RGBA::operator HSVA() const
{
	return Convert2HSVA();
}

RGBA RGBA::operator*(RGBA const& col) const
{
	float k = col.a / (col.a + a);

	return RGBA(
		r + (col.r - r) * k,
		g + (col.g - g) * k,
		b + (col.b - b) * k,
		std::max(a, col.a)
	);
}

RGBA& RGBA::operator*=(RGBA const& col)
{
	float k = col.a / (col.a + a);
	
	r = r + (col.r - r) * k;
	g = g + (col.g - g) * k;
	b = b + (col.b - b) * k;
	a =	std::max(a, col.a);

	return *this;
}

RGBA RGBA::operator>>(size_t n) const
{
	char c = n % 3;
	RGBA col{ r,g,b,a };

	switch (c)
	{
	case 0:
		break;
	case 1:
		col = { b, r, g, a };
		break;
	case 2:
		col = { g, b, r, a };
		break;
	}
	return col;
}

RGBA RGBA::operator<<(size_t n) const
{
	char c = n % 3;
	RGBA col{ r,g,b,a };

	switch (c)
	{
	case 0:
		break;
	case 1:
		col = { g, b, r, a };
		break;
	case 2:
		col = { b, r, g, a };
		break;
	}
	return col;
}

bool RGBA::operator==(RGBA const& o) const
{
	return r == o.r && g == o.g && b == o.b && a == o.a;
}

RGBA RGBA::Lerp(RGBA const& a, RGBA const& b, float t)
{
	return RGBA(a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t, a.a + (b.a - a.a) * t);
}

RGBA RGBA::Random()
{
	HSVA hsva;
	hsva.h = rand() % 361;
	return hsva;
}

bool RGBA::RGB_equals(RGBA const& col1, RGBA const& col2)
{
	return col1.r == col2.r && col1.g == col2.g && col1.b == col2.b;
}

bool RGBA::RGBA_equals(RGBA const& col1, RGBA const& col2)
{
	return col1.r == col2.r && col1.g == col2.g && col1.b == col2.b && col1.a == col2.a;
}

void RGBA::Shift()
{
	uint8_t _r = r;
	r = g; g = b; b = _r;
}

RGBA RGBA::Black   { 0.0f, 0.0f, 0.0f };
RGBA RGBA::Red     { 1.0f, 0.0f, 0.0f };
RGBA RGBA::Green   { 0.0f, 1.0f, 0.0f };
RGBA RGBA::Blue	   { 0.0f, 0.0f, 1.0f };
RGBA RGBA::Yellow  { 1.0f, 1.0f, 0.0f };
RGBA RGBA::Cyan    { 0.0f, 1.0f, 1.0f };
RGBA RGBA::Magenta { 1.0f, 0.0f, 1.0f };
RGBA RGBA::White   { 1.0f, 1.0f, 1.0f };

RGBA RGBA::Amber		{ 1.0f, 0.5f, 0.0f };
RGBA RGBA::Pink		    { 1.0f, 0.0f, 0.5f };
RGBA RGBA::PoisonGreen  { 0.5f, 1.0f, 0.0f };
RGBA RGBA::SpringGreen  { 0.0f, 1.0f, 0.5f };
RGBA RGBA::Azure		{ 0.0f, 0.5f, 1.0f };
RGBA RGBA::Violet		{ 0.5f, 0.0f, 1.0f };

RGBA RGBA::Transparent { 0.0f, 0.0f, 0.0f, 0.0f };

RGBA_::RGBA_(float red, float green, float blue, float alpha) :
	r(red),
	g(green),
	b(blue),
	a(alpha)
{}
