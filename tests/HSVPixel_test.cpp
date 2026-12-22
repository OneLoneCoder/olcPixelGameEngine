#define OLC_PGE_APPLICATION
#define OLC_PGE_HEADLESS
#include "../olcPixelGameEngine.h"

#include <cassert>
#include <cstdlib>

namespace
{
	void expect_near(const char* label, int actual, int expected, int tolerance)
	{
		if (std::abs(actual - expected) > tolerance)
		{
			std::fprintf(stderr, "%s: expected %d +/- %d, got %d\n",
				label, expected, tolerance, actual);
			std::abort();
		}
	}

	void test_known_rgb_colors()
	{
		struct TestCase
		{
			olc::Pixel rgb;
			int h;
			int s;
			int v;
		};

		const TestCase cases[] = {
			{ olc::Pixel(255, 0, 0), 0, 255, 255 },
			{ olc::Pixel(0, 255, 0), 85, 255, 255 },
			{ olc::Pixel(0, 0, 255), 170, 255, 255 },
			{ olc::Pixel(255, 255, 0), 42, 255, 255 },
			{ olc::Pixel(0, 255, 255), 127, 255, 255 },
			{ olc::Pixel(255, 0, 255), 212, 255, 255 },
			{ olc::Pixel(255, 255, 255), 0, 0, 255 },
			{ olc::Pixel(128, 128, 128), 0, 0, 128 },
			{ olc::Pixel(0, 0, 0), 0, 0, 0 },
		};

		for (const TestCase& test : cases)
		{
			olc::HSVPixel hsv;
			hsv.from_rgb(test.rgb);
			expect_near("hue", hsv.h, test.h, 1);
			expect_near("saturation", hsv.s, test.s, 1);
			expect_near("value", hsv.v, test.v, 1);

			olc::Pixel result = hsv.to_rgb();
			if (std::abs(result.r - test.rgb.r) > 3 ||
				std::abs(result.g - test.rgb.g) > 3 ||
				std::abs(result.b - test.rgb.b) > 3)
			{
				std::fprintf(stderr,
					"known round-trip failed for RGB(%d,%d,%d): got RGB(%d,%d,%d), HSV(%d,%d,%d)\n",
					test.rgb.r, test.rgb.g, test.rgb.b,
					result.r, result.g, result.b, hsv.h, hsv.s, hsv.v);
				std::abort();
			}
		}
	}

	void test_constructors()
	{
		olc::HSVPixel defaultValue;
		assert(defaultValue.h == 0);
		assert(defaultValue.s == 0);
		assert(defaultValue.v == 0);

		olc::HSVPixel initialized(21, 42, 84);
		assert(initialized.h == 21);
		assert(initialized.s == 42);
		assert(initialized.v == 84);

		olc::Pixel result = initialized.to_rgb();
		assert(result.a == olc::nDefaultAlpha);
	}

	void test_exhaustive_rgb_round_trips()
	{
		int maximumDifference = 0;
		int worstR = 0;
		int worstG = 0;
		int worstB = 0;
		int worstResultR = 0;
		int worstResultG = 0;
		int worstResultB = 0;
		int worstH = 0;
		int worstS = 0;
		int worstV = 0;

		for (int r = 0; r < 256; ++r)
		{
			for (int g = 0; g < 256; ++g)
			{
				for (int b = 0; b < 256; ++b)
				{
					olc::Pixel original(
						static_cast<uint8_t>(r),
						static_cast<uint8_t>(g),
						static_cast<uint8_t>(b));

					olc::HSVPixel hsv;
					hsv.from_rgb(original);
					olc::Pixel result = hsv.to_rgb();

					int differenceR = std::abs(result.r - original.r);
					int differenceG = std::abs(result.g - original.g);
					int differenceB = std::abs(result.b - original.b);
					int difference = std::max(differenceR, std::max(differenceG, differenceB));

					if (difference > maximumDifference)
					{
						maximumDifference = difference;
						worstR = r;
						worstG = g;
						worstB = b;
						worstResultR = result.r;
						worstResultG = result.g;
						worstResultB = result.b;
						worstH = hsv.h;
						worstS = hsv.s;
						worstV = hsv.v;
					}
				}
			}
		}

		std::fprintf(stdout,
			"exhaustive RGB round-trip complete; maximum channel error: %d\n"
			"worst RGB(%d,%d,%d) -> HSV(%d,%d,%d) -> RGB(%d,%d,%d)\n",
			maximumDifference,
			worstR, worstG, worstB,
			worstH, worstS, worstV,
			worstResultR, worstResultG, worstResultB);

		assert(maximumDifference <= 3);
	}
}

int main()
{
	test_constructors();
	test_known_rgb_colors();
	test_exhaustive_rgb_round_trips();
	std::fprintf(stdout, "HSVPixel tests passed\n");
	return 0;
}
