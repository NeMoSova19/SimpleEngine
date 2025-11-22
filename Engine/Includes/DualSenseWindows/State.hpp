#pragma once

#define DS5_ISTATE_BTX_SQUARE 0x10
#define DS5_ISTATE_BTX_CROSS 0x20
#define DS5_ISTATE_BTX_CIRCLE 0x40
#define DS5_ISTATE_BTX_TRIANGLE 0x80
#define DS5_ISTATE_DPAD_LEFT 0x01
#define DS5_ISTATE_DPAD_DOWN 0x02
#define DS5_ISTATE_DPAD_RIGHT 0x04
#define DS5_ISTATE_DPAD_UP 0x08

#define DS5_ISTATE_BTN_A_LEFT_BUMPER 0x01
#define DS5_ISTATE_BTN_A_RIGHT_BUMPER 0x02
#define DS5_ISTATE_BTN_A_LEFT_TRIGGER 0x04
#define DS5_ISTATE_BTN_A_RIGHT_TRIGGER 0x08
#define DS5_ISTATE_BTN_A_SELECT 0x10
#define DS5_ISTATE_BTN_A_MENU 0x20
#define DS5_ISTATE_BTN_A_LEFT_STICK 0x40
#define DS5_ISTATE_BTN_A_RIGHT_STICK 0x80

#define DS5_ISTATE_BTN_B_PLAYSTATION_LOGO 0x01
#define DS5_ISTATE_BTN_B_PAD_BUTTON 0x02
#define DS5_ISTATE_BTN_B_MIC_BUTTON 0x04

#define DS5_OSTATE_PLAYER_LED_LEFT 0x01
#define DS5_OSTATE_PLAYER_LED_MIDDLE_LEFT 0x02
#define DS5_OSTATE_PLAYER_LED_MIDDLE 0x04
#define DS5_OSTATE_PLAYER_LED_MIDDLE_RIGHT 0x08
#define DS5_OSTATE_PLAYER_LED_RIGHT 0x10

namespace DS5 {

	struct AnalogStick {
		char x;
		char y;
	};

	typedef struct _Vec3 {
		short x;
		short y;
		short z;
	} Vector3, Vec3;

	struct Color {
		unsigned char r{ 0 };
		unsigned char g{ 0 };
		unsigned char b{ 0 };
	};

	struct Touch {
		unsigned int x;

		unsigned int y;

		bool down;

		unsigned char id;
	};

	struct Battery {
		bool chargin;

		bool fullyCharged;

		unsigned char level;
	};

	enum class MicLed : unsigned char{
		OFF = 0x00,

		ON = 0x01,

		PULSE = 0x02,
	};

	enum class TriggerEffectType : unsigned char {
		NoResitance = 0x00,

		ContinuousResitance = 0x01,

		SectionResitance = 0x02,

		EffectEx = 0x26,

		Calibrate = 0xFC,
	};

	struct TriggerEffect {
		TriggerEffectType effectType;

		union {
			unsigned char _u1_raw[6];

			struct {
				unsigned char startPosition;

				unsigned char force;

				unsigned char _pad[4];
			} Continuous;

			struct {
				unsigned char startPosition;

				unsigned char endPosition;
				
				unsigned char _pad[4];
			} Section;

			struct {
				unsigned char startPosition;

				bool keepEffect;

				unsigned char beginForce;

				unsigned char middleForce;

				unsigned char endForce;

				unsigned char frequency;
			} EffectEx;
		};
	};

	enum LedBrightness : unsigned char {
		LOW = 0x02,

		MEDIUM = 0x01,

		HIGH = 0x00,
	} ;

	struct PlayerLeds {
		unsigned char bitmask{ 0 };

		bool playerLedFade{ false };

		LedBrightness brightness{ LedBrightness::HIGH };
	};

	struct InputState {

		AnalogStick leftStick;

		AnalogStick rightStick;

		unsigned char leftTrigger;

		unsigned char rightTrigger;

		unsigned char buttonsAndDpad;

		unsigned char buttonsA;

		unsigned char buttonsB;

		Vector3 accelerometer;

		Vector3 gyroscope;

		Touch touchPoint1;

		Touch touchPoint2;

		Battery battery;

		bool headPhoneConnected;

		unsigned char leftTriggerFeedback;

		unsigned char rightTriggerFeedback;
	};

	struct OutputState {

		unsigned char leftRumble{ 0 };

		unsigned char rightRumble{ 0 };

		MicLed microphoneLed{ MicLed::OFF };

		bool disableLeds{ false };

		PlayerLeds playerLeds;

		Color lightbar;

		TriggerEffect leftTriggerEffect;

		TriggerEffect rightTriggerEffect;

	};
}