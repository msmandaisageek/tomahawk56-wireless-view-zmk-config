/*
 * &rgb_lc HUE SAT
 * Sets the underglow hue (0-359) and saturation (0-100) but keeps the
 * current brightness, so brightness set with the brightness keys survives
 * layer changes. Runs on both halves; the left (central) half supplies its
 * brightness so both halves end up identical.
 */

#define DT_DRV_COMPAT zmk_behavior_rgb_layer_color

#include <zephyr/device.h>
#include <zephyr/sys/util.h>
#include <drivers/behavior.h>
#include <zephyr/logging/log.h>

#include <zmk/behavior.h>
#include <zmk/rgb_underglow.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

#define LC_HAS_BRT BIT(16)

/* On the central half: attach the current brightness so the right half uses the same value */
static int lc_convert(struct zmk_behavior_binding *binding,
                      struct zmk_behavior_binding_event event) {
    struct zmk_led_hsb cur = zmk_rgb_underglow_calc_brt(0);
    binding->param2 = (binding->param2 & 0xFF) | ((uint32_t)cur.b << 8) | LC_HAS_BRT;
    return 0;
}

static int lc_pressed(struct zmk_behavior_binding *binding,
                      struct zmk_behavior_binding_event event) {
    uint32_t hue = binding->param1;
    uint32_t sat = binding->param2 & 0xFF;
    uint8_t brt;

    if (binding->param2 & LC_HAS_BRT) {
        brt = (binding->param2 >> 8) & 0xFF;
    } else {
        brt = zmk_rgb_underglow_calc_brt(0).b;
    }

    struct zmk_led_hsb color = {
        .h = (uint16_t)MIN(hue, 359U),
        .s = (uint8_t)MIN(sat, 100U),
        .b = brt,
    };

    int err = zmk_rgb_underglow_set_hsb(color);
    if (err) {
        LOG_ERR("rgb_layer_color: set_hsb failed (%d)", err);
    }
    return ZMK_BEHAVIOR_OPAQUE;
}

static int lc_released(struct zmk_behavior_binding *binding,
                       struct zmk_behavior_binding_event event) {
    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api lc_driver_api = {
    .binding_convert_central_state_dependent_params = lc_convert,
    .binding_pressed = lc_pressed,
    .binding_released = lc_released,
    .locality = BEHAVIOR_LOCALITY_GLOBAL,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .get_parameter_metadata = zmk_behavior_get_empty_param_metadata,
#endif
};

#define LC_INST(n)                                                                                 \
    BEHAVIOR_DT_INST_DEFINE(n, NULL, NULL, NULL, NULL, POST_KERNEL,                                \
                            CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &lc_driver_api);

DT_INST_FOREACH_STATUS_OKAY(LC_INST)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
