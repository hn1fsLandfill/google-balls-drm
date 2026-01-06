#include <libinput.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <graphics.h>
#include <libudev.h>
#include <stdio.h>
#include <string.h>

int mx = 50;
int my = 50;
struct libinput *li;

static int open_restricted(const char *path, int flags, void *user_data) {
    int fd = open(path, flags);
    return fd < 0 ? -errno : fd;
}
 
static void close_restricted(int fd, void *user_data) {
    close(fd);
}
 
const static struct libinput_interface interface = {
    .open_restricted = open_restricted,
    .close_restricted = close_restricted,
};

void init_input() { 
	struct udev *udev_context = udev_new();
	li = libinput_udev_create_context(&interface, NULL, udev_context);
	libinput_log_set_priority(li, LIBINPUT_LOG_PRIORITY_DEBUG);
    libinput_udev_assign_seat(li, "seat0");
}

void poll_input() {
	int ret = libinput_dispatch(li);
	if(ret == -EAGAIN) return;
	else if(ret < 0) {
		printf("wTF %s\n", strerror(-ret));
	}

	struct libinput_event *event = libinput_get_event(li);
	if(event == NULL) return;

	enum libinput_event_type event_type = libinput_event_get_type(event);

	if(event_type == LIBINPUT_EVENT_TOUCH_MOTION || event_type == LIBINPUT_EVENT_TOUCH_DOWN) {
		struct libinput_event_touch *touch = libinput_event_get_touch_event(event);
		mx = libinput_event_touch_get_x_transformed(touch, gw);
		my = libinput_event_touch_get_y_transformed(touch, gh);
	} else if(event_type == LIBINPUT_EVENT_POINTER_MOTION_ABSOLUTE) {
		struct libinput_event_pointer *pointer = libinput_event_get_pointer_event(event);
		mx = libinput_event_pointer_get_absolute_x_transformed(pointer, gw);
		my = libinput_event_pointer_get_absolute_y_transformed(pointer, gh);
	} else if(event_type == LIBINPUT_EVENT_POINTER_MOTION) {
		struct libinput_event_pointer *pointer = libinput_event_get_pointer_event(event);
		int dx = libinput_event_pointer_get_dx(pointer);
		int dy = libinput_event_pointer_get_dy(pointer);

		mx += dx;
		my += dy;

		if(mx < 0) mx = 0;
		else if(mx > gw) mx = gw;

		if(my < 0) my = 0;
		else if(my > gh) my = gh;
	}

	libinput_event_destroy(event);
}