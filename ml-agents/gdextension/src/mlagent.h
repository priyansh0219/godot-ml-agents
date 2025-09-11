#ifndef MLAGENT_H
#define MLAGENT_H

#include <godot_cpp/classes/node3d.hpp>
#include <action_buffers.h>
#include <vector_sensor.h>
#include <godot_cpp/core/gdvirtual.gen.inc>

namespace godot
{

	class MLAgent : public Node3D
	{
		GDCLASS(MLAgent, Node3D)

	private:
		float m_reward = 0.f;
		bool m_require_script_impls = true;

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
	};

}

#endif