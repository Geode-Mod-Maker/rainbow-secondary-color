#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <cmath>

using namespace geode::prelude;

// Rainbow speed in degrees per second. Full cycle = 360 / speed seconds.
// 40 = 9 seconds per cycle. Lower is slower, higher is faster.
static constexpr float RAINBOW_SPEED = 40.f;

// Converts a hue (0-360) to a fully saturated RGB color
static ccColor3B hueToRGB(float hue) {
	float h = std::fmod(hue, 360.f) / 60.f;
	float x = 1.f - std::fabs(std::fmod(h, 2.f) - 1.f);
	float r = 0.f, g = 0.f, b = 0.f;

	if (h < 1.f)      { r = 1.f; g = x; }
	else if (h < 2.f) { r = x;   g = 1.f; }
	else if (h < 3.f) { g = 1.f; b = x; }
	else if (h < 4.f) { g = x;   b = 1.f; }
	else if (h < 5.f) { r = x;   b = 1.f; }
	else              { r = 1.f; b = x; }

	return ccColor3B{
		static_cast<GLubyte>(r * 255),
		static_cast<GLubyte>(g * 255),
		static_cast<GLubyte>(b * 255)
	};
}

class $modify(RainbowPlayer, PlayerObject) {
	struct Fields {
		float hue = 0.f;
	};

	void update(float dt) {
		PlayerObject::update(dt);

		// Only touch the real players in a level (not menu icons or ghosts)
		auto layer = GJBaseGameLayer::get();
		if (!layer) return;
		if (this != layer->m_player1 && this != layer->m_player2) return;

		auto fields = m_fields.self();
		fields->hue = std::fmod(fields->hue + dt * RAINBOW_SPEED, 360.f);

		// Only the secondary color changes, the primary is untouched
		this->setSecondColor(hueToRGB(fields->hue));
	}
};
