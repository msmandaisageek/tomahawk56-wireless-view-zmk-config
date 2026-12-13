# Custom key action: set the lighting color for a layer without changing brightness
target_sources_ifdef(CONFIG_ZMK_BEHAVIOR_RGB_LAYER_COLOR app PRIVATE src/behavior_rgb_layer_color.c)
