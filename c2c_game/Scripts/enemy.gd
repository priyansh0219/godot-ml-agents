extends CharacterBody3D
@export var gravity: float = 20.0

func _physics_process(delta: float) -> void:
	# Apply gravity
	if not is_on_floor():
		velocity.y -= gravity * delta
	else:
		velocity.y = 0
	move_and_slide()


@export var enemy_scene: PackedScene   # assign your enemy scene in inspector

func _ready() -> void:
	spawn_enemy()
	
func spawn_enemy() -> void:
	

	# Pick a random X and Z between -50 and 50
	var x = randf_range(-20, 20)
	var z = randf_range(-20, 20)
	
	# Spawn at Y=3.901 (adjust if your ground is higher/lower)
	global_transform.origin = Vector3(x, 3.901, z)
	
