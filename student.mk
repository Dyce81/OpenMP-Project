# Editable build settings. Uncomment or add assignments below.
# Standard options: CC, CPPFLAGS, CFLAGS, LDFLAGS, LDLIBS.
# Use += to extend defaults, or = to replace them.
CFLAGS += -O3 -march=native -ffast-math -fvect-cost-model=very-cheap -fsimd-cost-model=unlimited -fopenmp
# CPPFLAGS += -DMY_OPTION=1
LDFLAGS := -fopenmp
# LDLIBS += -lmy_library
# Command-line assignments take precedence, e.g. make CFLAGS="-O2 -Wall".

