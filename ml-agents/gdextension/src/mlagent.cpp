#include "mlagent.h"
#include "mlagents_manager.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void MLAgent::_bind_methods()
{
	// Bind property to optionally enforce script implementations
	ClassDB::bind_method(D_METHOD("set_require_script_impls", "required"), &MLAgent::set_require_script_impls);
	ClassDB::bind_method(D_METHOD("is_require_script_impls"), &MLAgent::is_require_script_impls);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "require_script_impls"), "set_require_script_impls", "is_require_script_impls");

	// Expose callable method(s)
	ClassDB::bind_method(D_METHOD("end_episode"), &MLAgent::end_episode);

	// Bind virtuals so GDScript can override them
	GDVIRTUAL_BIND(on_episode_begin);
	GDVIRTUAL_BIND(episode_interrupted);
	// GDVIRTUAL_BIND(end_episode);
	GDVIRTUAL_BIND(on_actions_received, "actions");
	GDVIRTUAL_BIND(collect_observations, "sensor");
}

MLAgent::MLAgent()
{
}

MLAgent::~MLAgent()
{
}

void MLAgent::_ready()
{
	if (MLAgentsManager::get_singleton())
	{
		MLAgentsManager::get_singleton()->register_agent(this);
	}

	// Optionally warn at startup if required virtuals are not implemented in script
	if (m_require_script_impls)
	{
		bool missing_any = false;
		if (!GDVIRTUAL_IS_OVERRIDDEN(on_episode_begin))
		{
			UtilityFunctions::push_warning("MLAgent: GDScript did not implement on_episode_begin()");
			missing_any = true;
		}
		if (!GDVIRTUAL_IS_OVERRIDDEN(episode_interrupted))
		{
			UtilityFunctions::push_warning("MLAgent: GDScript did not implement episode_interrupted()");
			missing_any = true;
		}
		if (!GDVIRTUAL_IS_OVERRIDDEN(on_actions_received))
		{
			UtilityFunctions::push_warning("MLAgent: GDScript did not implement on_actions_received(actions: ActionBuffers)");
			missing_any = true;
		}
		if (!GDVIRTUAL_IS_OVERRIDDEN(collect_observations))
		{
			UtilityFunctions::push_warning("MLAgent: GDScript did not implement collect_observations(sensor: VectorSensor)");
			missing_any = true;
		}

		if (missing_any)
		{
			UtilityFunctions::push_warning("MLAgent: Some required callbacks are missing. You can turn off warnings by unchecking 'require_script_impls'.");
		}
	}
}

void MLAgent::_exit_tree()
{
	if (MLAgentsManager::get_singleton())
	{
		MLAgentsManager::get_singleton()->unregister_agent(this);
	}
}

void MLAgent::_process(double delta)
{
}

void MLAgent::on_episode_begin()
{
	GDVIRTUAL_CALL(on_episode_begin);
}

void MLAgent::episode_interrupted()
{
	GDVIRTUAL_CALL(episode_interrupted);
}

void MLAgent::end_episode()
{
}

void MLAgent::add_reward(float p_increment)
{
	m_reward += p_increment;
}

void MLAgent::set_reward(float p_reward)
{
	m_reward = p_reward;
}

void MLAgent::on_actions_received(const ActionBuffers &actions)
{
	// Note: pass pointer for GDVirtual signature
	ActionBuffers *actions_ptr = const_cast<ActionBuffers *>(&actions);
	GDVIRTUAL_CALL(on_actions_received, actions_ptr);
}

void MLAgent::collect_observations(VectorSensor &sensor)
{
	VectorSensor *sensor_ptr = &sensor;
	GDVIRTUAL_CALL(collect_observations, sensor_ptr);
}
