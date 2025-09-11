extends MLAgent

func on_episode_begin() -> void:
	pass
	
func episode_interrupted() -> void:
	pass

func on_actions_received(actions: ActionBuffers) -> void:
	pass

func collect_observations(sensor: VectorSensor) -> void:
	pass
