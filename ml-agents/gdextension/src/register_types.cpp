#include "register_types.h"

#include "mlagent.h"
#include "action_buffers.h"
#include "mlagents_manager.h"
#include "vector_sensor.h"

#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>
#include <godot_cpp/classes/engine.hpp>

using namespace godot;

void initialize_example_module(ModuleInitializationLevel p_level)
{
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE)
	{
		return;
	}

	GDREGISTER_RUNTIME_CLASS(MLAgent);
	GDREGISTER_RUNTIME_CLASS(ActionBuffers);
	GDREGISTER_RUNTIME_CLASS(MLAgentsManager);
	GDREGISTER_RUNTIME_CLASS(VectorSensor);

	

	// Create and register Engine singleton
	MLAgentsManager *manager = memnew(MLAgentsManager);
	Engine::get_singleton()->register_singleton("MLAgents", manager);
}

void uninitialize_example_module(ModuleInitializationLevel p_level)
{
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE)
	{
		return;
	}

	if (Engine::get_singleton()->has_singleton("MLAgents"))
	{
		Object *obj = Engine::get_singleton()->get_singleton("MLAgents");
		Engine::get_singleton()->unregister_singleton("MLAgents");
		if (obj)
		{
			memdelete(obj);
		}
	}
}

extern "C"
{
	// Initialization.
	GDExtensionBool GDE_EXPORT godot_ml_agents_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization)
	{
		godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

		init_obj.register_initializer(initialize_example_module);
		init_obj.register_terminator(uninitialize_example_module);
		init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

		return init_obj.init();
	}
}