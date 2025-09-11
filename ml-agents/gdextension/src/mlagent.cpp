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

	// Editor-exposed properties for model configuration
	ClassDB::bind_method(D_METHOD("set_inputs", "v"), &MLAgent::set_inputs);
	ClassDB::bind_method(D_METHOD("get_inputs"), &MLAgent::get_inputs);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "ml/inputs"), "set_inputs", "get_inputs");

	ClassDB::bind_method(D_METHOD("set_hidden_layers", "v"), &MLAgent::set_hidden_layers);
	ClassDB::bind_method(D_METHOD("get_hidden_layers"), &MLAgent::get_hidden_layers);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "ml/hidden_layers"), "set_hidden_layers", "get_hidden_layers");

	ClassDB::bind_method(D_METHOD("set_hidden_neurons", "v"), &MLAgent::set_hidden_neurons);
	ClassDB::bind_method(D_METHOD("get_hidden_neurons"), &MLAgent::get_hidden_neurons);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "ml/hidden_neurons"), "set_hidden_neurons", "get_hidden_neurons");

	ClassDB::bind_method(D_METHOD("set_num_cont_actions", "v"), &MLAgent::set_num_cont_actions);
	ClassDB::bind_method(D_METHOD("get_num_cont_actions"), &MLAgent::get_num_cont_actions);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "ml/num_cont_actions"), "set_num_cont_actions", "get_num_cont_actions");

	ClassDB::bind_method(D_METHOD("set_discrete_actions_array", "arr"), &MLAgent::set_discrete_actions_array);
	ClassDB::bind_method(D_METHOD("get_discrete_actions_array"), &MLAgent::get_discrete_actions_array);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "ml/discrete_actions", PROPERTY_HINT_ARRAY_TYPE, "int"), "set_discrete_actions_array", "get_discrete_actions_array");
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
		m_agent_id = MLAgentsManager::get_singleton()->register_agent(this);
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
		if (m_agent_id >= 0)
			MLAgentsManager::get_singleton()->unregister_agent_by_id(m_agent_id);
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
	if (MLAgentsManager::get_singleton() && m_agent_id >= 0)
	{
		MLAgentsManager::get_singleton()->end_agent_episode_by_id(m_agent_id);
	}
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

// ----- Editor properties helpers -----
void MLAgent::set_hidden_layers(int v)
{
	m_hidden_layers = v < 0 ? 0 : v;
	// Rebuild m_hiddens to match layers x neurons, if neurons set
	m_hiddens.assign(m_hidden_layers, m_hidden_neurons);
}

void MLAgent::set_hidden_neurons(int v)
{
	m_hidden_neurons = v < 0 ? 0 : v;
	m_hiddens.assign(m_hidden_layers, m_hidden_neurons);
}

void MLAgent::set_discrete_actions_array(const Array &arr)
{
	m_num_disc_actions.clear();
	m_num_disc_actions.reserve(arr.size());
	for (int i = 0; i < arr.size(); ++i)
	{
		Variant v = arr[i];
		if (v.get_type() == Variant::INT)
		{
			int val = static_cast<int>(v);
			m_num_disc_actions.push_back(val);
		}
	}
}

Array MLAgent::get_discrete_actions_array() const
{
	Array arr;
	arr.resize(static_cast<int>(m_num_disc_actions.size()));
	for (int i = 0; i < static_cast<int>(m_num_disc_actions.size()); ++i)
	{
		arr[i] = m_num_disc_actions[i];
	}
	return arr;
}
