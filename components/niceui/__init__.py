import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import climate

DEPENDENCIES = ["web_server", "climate"]

niceui_ns = cg.esphome_ns.namespace("niceui")
NiceUi = niceui_ns.class_("NiceUi", cg.Component)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(NiceUi),
        cv.Required("climate_id"): cv.use_id(climate.Climate),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[cv.CONF_ID])
    await cg.register_component(var, config)
    clim = await cg.get_variable(config["climate_id"])
    cg.add(var.set_climate(clim))
