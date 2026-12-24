import esphome.codegen as cg
import esphome.config_validation as cv
import esphome.final_validate as fv
from esphome.components.cc1101 import CC1101Component
from esphome.const import CONF_ID
from esphome.core import CORE

CODEOWNERS = ["@bbaumgartl"]
DEPENDENCIES = ["cc1101"]

ansonic_ns = cg.esphome_ns.namespace("ansonic_sf433_1")
AnsonicSF4331 = ansonic_ns.class_("AnsonicSF4331", cg.Component)

CONF_CC1101_ID = "cc1101_id"
CONF_CODE = "code"
CONF_FSK_DEVIATION = "fsk_deviation"
CONF_GDO0_PIN = "gdo0_pin"
CONF_PACKET_MODE = "packet_mode"


def validate_code(value):
    value = cv.string_strict(value)
    if len(value) != 10 or any(c not in "01" for c in value):
        raise cv.Invalid('code must be the 10 DIP switches as 0/1, e.g. "0011100100"')
    return value


CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(AnsonicSF4331),
        cv.GenerateID(CONF_CC1101_ID): cv.use_id(CC1101Component),
        cv.Required(CONF_CODE): validate_code,
    }
).extend(cv.COMPONENT_SCHEMA)


def radio_config(full_config, radio_id):
    return next(c for c in full_config["cc1101"] if c[CONF_ID] == radio_id)


def final_validate(config):
    radio_conf = radio_config(fv.full_config.get(), config[CONF_CC1101_ID])
    if CONF_GDO0_PIN not in radio_conf:
        raise cv.Invalid("ansonic_sf433_1 needs gdo0_pin set on the cc1101")
    if radio_conf.get(CONF_PACKET_MODE):
        raise cv.Invalid("ansonic_sf433_1 needs the cc1101 without packet_mode")


FINAL_VALIDATE_SCHEMA = final_validate


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    radio = await cg.get_variable(config[CONF_CC1101_ID])
    radio_conf = radio_config(CORE.config, config[CONF_CC1101_ID])
    cg.add(var.set_radio(radio))
    cg.add(var.set_pin(await cg.get_variable(radio_conf[CONF_GDO0_PIN][CONF_ID])))
    cg.add(var.set_code(int(config[CONF_CODE], 2)))
    # The remote's deviation, unless fsk_deviation is set on the cc1101.
    if CONF_FSK_DEVIATION not in radio_conf:
        cg.add(radio.set_fsk_deviation(3500.0))
