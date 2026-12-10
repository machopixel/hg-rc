# Vulkan headers

Copies of `vk_platform.h`, `vulkan.h`, `vulkan_core.h`, the platform headers `vulkan_win32.h`, `vulkan_xlib.h`,
`vulkan_xlib_xrandr.h`, `vulkan_xcb.h`, `vulkan_wayland.h`, `vulkan_metal.h`, `vulkan_macos.h`, and the `vk_video`
folder from the Khronos Vulkan-Headers (release v1.4.368, github.com/KhronosGroup/Vulkan-Headers; licence
in the SPDX line at the top of each file). They are only needed to compile HGVK; the game loads `vulkan-1.dll` at run
time, so the Vulkan SDK is not required to build or run the game. Before that: v1.3.275.
