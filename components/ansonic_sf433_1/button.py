import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import button

from . import ansonic_ns

DEPENDENCIES = ["ansonic_sf433_1"]

CONF_BUTTON = "button"
CONF_DURATION = "duration"

AnsonicButton = ansonic_ns.class_("AnsonicButton", button.Button, cg.Component)

CONFIG_SCHEMA = (
    button.button_schema(AnsonicButton)
    .extend(
        {
            cv.Optional(CONF_BUTTON, default=0): cv.int_range(min=0, max=3),
            cv.Optional(
                CONF_DURATION, default="500ms"
            ): cv.positive_time_period_milliseconds,
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
)


async def to_code(config):
    var = await button.new_button(config)
    await cg.register_component(var, config)
    cg.add(var.set_button(config[CONF_BUTTON]))
    cg.add(var.set_duration(config[CONF_DURATION].total_milliseconds))
