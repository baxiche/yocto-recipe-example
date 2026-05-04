# Recipe for a simple Hello World application
SUMMARY = "just for fun"
DESCRIPTION = "A minimal C program just for fun"

LICENSE = "CLOSED"

DEPENDS = "boost dbus sdbusplus"

SRC_URI = " \
    file://emit_manager_added.cpp \
    file://emit_manager_added.service \
    file://emit_root_added.cpp \
    file://emit_root_added.service \
    file://monitor_interface.cpp \
    file://monitor_interface.service \
    file://meson.build"

inherit meson pkgconfig systemd

SYSTEMD_SERVICE:${PN} = " \
  emit_manager_added.service \
  emit_root_added.service \
  monitor_interface.service \
"

# Source directory
S = "${UNPACKDIR}"
