#pragma once

enum MotionAutoAction { MOTION_NONE, MOTION_START };

struct MotionAutoState {
	bool armed = false;
};

static inline MotionAutoAction motionAutoStep(MotionAutoState &st, double speedKmh, double startSpeedKmh) {
	double armBelow = startSpeedKmh * 0.5;
	if (speedKmh <= armBelow) {
		st.armed = true;
		return MOTION_NONE;
	}
	if (st.armed && speedKmh >= startSpeedKmh) {
		st.armed = false;
		return MOTION_START;
	}
	return MOTION_NONE;
}
