# Project Name
TARGET = VoxCaelaPod1

# Sources
CPP_SOURCES = VoxCaelaPod1.cpp SwellFilter.cpp Control.cpp


# Library Locations
LIBDAISY_DIR = ../../libDaisy/
DAISYSP_DIR = ../../DaisySP/

# Library Flags
LDFLAGS += -u _printf_float

# Core location, and generic Makefile.
SYSTEM_FILES_DIR = $(LIBDAISY_DIR)/core
include $(SYSTEM_FILES_DIR)/Makefile
