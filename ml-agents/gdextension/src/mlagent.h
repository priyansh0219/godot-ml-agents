#ifndef MLAGENT_H
#define MLAGENT_H

#include <godot_cpp/classes/node3d.hpp>
#include <action_buffers.h>
#include <vector_sensor.h>
#include <godot_cpp/core/gdvirtual.gen.inc>
#include <godot_cpp/variant/array.hpp>
#include <vector>

namespace godot
{

	class MLAgent : public Node3D
	{
		GDCLASS(MLAgent, Node3D)

	private:
		float m_reward = 0.f;
		bool m_require_script_impls = true;
		// Model properties provided by agent
		int m_inputs = 0;
		std::vector<int> m_hiddens;
		int m_hidden_layers = 0;
		int m_hidden_neurons = 0;
		int m_num_cont_actions = 0;
		std::vector<int> m_num_disc_actions;
		int m_agent_id = -1; // assigned by manager

	protected:
		static void _bind_methods();

	public:
		MLAgent();
		~MLAgent();

		void _ready() override;
		void _exit_tree() override;
		void _process(double p_delta) override;

		void on_episode_begin();
		void episode_interrupted();
		void end_episode();

		void add_reward(float p_increment);
		void set_reward(float p_reward);

		void on_actions_received(const ActionBuffers &actions);
		void collect_observations(VectorSensor &sensor);

		// Toggle whether to warn if required script implementations are missing.
		void set_require_script_impls(bool p_required) { m_require_script_impls = p_required; }
		bool is_require_script_impls() const { return m_require_script_impls; }

		// GDScript-overridable virtuals
		GDVIRTUAL0(on_episode_begin);
		GDVIRTUAL0(episode_interrupted);
		GDVIRTUAL1(on_actions_received, ActionBuffers *);
		GDVIRTUAL1(collect_observations, VectorSensor *);

		// Model props API (C++)
		// Agent id assigned by manager
		int get_agent_id() const { return m_agent_id; }
		void set_inputs(int v) { m_inputs = v; }
		int get_inputs() const { return m_inputs; }
		void set_hiddens(const std::vector<int> &v) { m_hiddens = v; }
		const std::vector<int> &get_hiddens() const { return m_hiddens; }
		void set_num_cont_actions(int v) { m_num_cont_actions = v; }
		int get_num_cont_actions() const { return m_num_cont_actions; }
		void set_num_disc_actions(const std::vector<int> &v) { m_num_disc_actions = v; }
		const std::vector<int> &get_num_disc_actions() const { return m_num_disc_actions; }

		// Editor-exposed props API (GDScript)
		void set_hidden_layers(int v);
		int get_hidden_layers() const { return m_hidden_layers; }
		void set_hidden_neurons(int v);
		int get_hidden_neurons() const { return m_hidden_neurons; }
		void set_discrete_actions_array(const Array &arr);
		Array get_discrete_actions_array() const;
	};

}

#endif