#include <Engine/System/StandartTypes.hpp>


HSVA::HSVA(uint16_t h, uint8_t s, uint8_t v, uint8_t a) :
	h(h),
	s(s),
	v(v),
	a(a)
{}

RGBA HSVA::Convert2RGBA() const
{
	uint8_t H = (h / 60) % 6;
	uint16_t V = (uint16_t)v;
	uint16_t V1 = (100 - s) * V / 100; // Vmin
	uint16_t Va = (V - V1) * (h % 60) / 60;
	uint16_t V2 = V1 + Va; // Vinc
	uint16_t V3 = V - Va; // Vdec

	V = V * 255 / 100;
	V1 = V1 * 255 / 100;
	V2 = V2 * 255 / 100;
	V3 = V3 * 255 / 100;

	switch (H)
	{
	case 0:
		return RGBA((uint8_t)V, (uint8_t)V2, (uint8_t)V1, a);
		break;
	case 1:
		return RGBA((uint8_t)V3, (uint8_t)V, (uint8_t)V1, a);
		break;
	case 2:
		return RGBA((uint8_t)V1, (uint8_t)V, (uint8_t)V2, a);
		break;
	case 3:
		return RGBA((uint8_t)V1, (uint8_t)V3, (uint8_t)V, a);
		break;
	case 4:
		return RGBA((uint8_t)V2, (uint8_t)V1, (uint8_t)V, a);
		break;
	case 5:
		return RGBA((uint8_t)V, (uint8_t)V1, (uint8_t)V3, a);
		break;
	}
	return RGBA(0, 0, 0, 255);

}

std::string HSVA::ToString() const
{
	return "HSVA = [" + std::to_string(h) + ", " + std::to_string(s) + ", " + std::to_string(v) + ", " + std::to_string(a) + ']';
}

HSVA::operator RGBA() const
{
	return Convert2RGBA();
}

HSVA::operator sf::Color() const
{
	return static_cast<sf::Color>(Convert2RGBA());
}





RGBA::RGBA(sf::Color sf_col) :
	r(sf_col.r),
	g(sf_col.g),
	b(sf_col.b),
	a(sf_col.a)
{}

RGBA::RGBA(uint8_t r, uint8_t g, uint8_t b, uint8_t a) :
	r(r),
	g(g),
	b(b),
	a(a)
{}

HSVA RGBA::Convert2HSVA() const
{
	auto [min, max] = std::minmax({ r, g, b });

	float R, G, B, S, V; uint16_t H;
	R = r / 255.f;
	G = g / 255.f;
	B = b / 255.f;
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

	return HSVA(H, (uint8_t)S, (uint8_t)V, a);
}

std::string RGBA::ToString() const
{
	return "RGBA = [" + std::to_string(r) + ", " + std::to_string(g) + ", " + std::to_string(b) + ", " + std::to_string(a) + ']';
}

RGBA::operator HSVA() const
{
	return Convert2HSVA();
}

RGBA::operator sf::Color() const
{
	return { r,g,b,a };
}

RGBA RGBA::operator*(RGBA const& col) const
{
	float k = (float)col.a / (col.a + a);

	return RGBA(
		r + (col.r - r) * k,
		g + (col.g - g) * k,
		b + (col.b - b) * k,
		std::max(a, col.a)
	);
}

RGBA& RGBA::operator*=(RGBA const& col)
{
	float k = (float)col.a / (col.a + a);
	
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

RGBA RGBA::Black   { 0,   0,   0   };
RGBA RGBA::Red     { 255, 0,   0   };
RGBA RGBA::Green   { 0,   255, 0   };
RGBA RGBA::Blue	   { 0,   0,   255 };
RGBA RGBA::Yellow  { 255, 255, 0   };
RGBA RGBA::Cyan    { 0,   255, 255 };
RGBA RGBA::Magenta { 255, 0,   255 };
RGBA RGBA::White   { 255, 255, 255 };

RGBA RGBA::Amber		  { 255, 127, 0   };
RGBA RGBA::Pink		      { 255, 0,   127 };
RGBA RGBA::PoisonGreen    { 127, 255, 0   };
RGBA RGBA::SpringGreen    { 0,   255, 127 };
RGBA RGBA::Azure		  { 0,   127, 255 };
RGBA RGBA::Violet		  { 127, 0,   255 };

RGBA RGBA::Transparent{ 0, 0, 0, 0 };