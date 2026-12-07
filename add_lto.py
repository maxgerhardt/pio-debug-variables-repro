# Link with link-time optimization. Together with "build_src_flags = -flto",
# the project's sources are optimized at link time, like in a builder that
# always uses -flto (also in debug builds). The framework (HAL) stays without
# LTO, so that unused HAL functions are still removed and the firmware fits.
Import("env")
env.Append(LINKFLAGS=["-flto"])
