#include <cstdio>
#include <cstdlib>
#include "../lib/WardriveShared/MotionAuto.h"

static int checks = 0;

static void expectAction(const char *name, MotionAutoAction got, MotionAutoAction want) {
	if (got != want) {
		std::printf("mismatch in %s: got %d want %d\n", name, (int)got, (int)want);
		std::exit(1);
	}
	checks++;
}

static void expectArmed(const char *name, bool got, bool want) {
	if (got != want) {
		std::printf("mismatch in %s: armed got %d want %d\n", name, (int)got, (int)want);
		std::exit(1);
	}
	checks++;
}

int main() {
	const double thr = 8.0;

	MotionAutoState a;
	expectAction("fresh_stationary", motionAutoStep(a, 0.0, thr), MOTION_NONE);
	expectArmed("fresh_stationary", a.armed, true);
	expectAction("drive_off_fires", motionAutoStep(a, 12.0, thr), MOTION_START);
	expectArmed("drive_off_fires", a.armed, false);

	expectAction("still_moving_no_repeat", motionAutoStep(a, 20.0, thr), MOTION_NONE);
	expectAction("still_moving_no_repeat2", motionAutoStep(a, 50.0, thr), MOTION_NONE);

	MotionAutoState b;
	expectAction("boot_already_moving_arm", motionAutoStep(b, 30.0, thr), MOTION_NONE);
	expectArmed("boot_already_moving_arm", b.armed, false);
	expectAction("boot_already_moving_no_fire", motionAutoStep(b, 40.0, thr), MOTION_NONE);

	MotionAutoState c;
	expectAction("park_arms", motionAutoStep(c, 1.0, thr), MOTION_NONE);
	expectArmed("park_arms", c.armed, true);
	expectAction("jitter_below_thr_no_fire", motionAutoStep(c, 6.0, thr), MOTION_NONE);
	expectArmed("jitter_still_armed", c.armed, true);
	expectAction("cross_thr_fires", motionAutoStep(c, 9.0, thr), MOTION_START);

	MotionAutoState d;
	motionAutoStep(d, 0.0, thr);
	motionAutoStep(d, 15.0, thr);
	expectAction("manual_stop_while_moving", motionAutoStep(d, 25.0, thr), MOTION_NONE);
	expectAction("slow_to_stop_rearms", motionAutoStep(d, 0.0, thr), MOTION_NONE);
	expectArmed("slow_to_stop_rearms", d.armed, true);
	expectAction("go_again_fires", motionAutoStep(d, 10.0, thr), MOTION_START);

	std::printf("PASS: motionAutoStep %d checks\n", checks);
	return 0;
}
