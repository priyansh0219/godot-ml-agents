extends CharacterBody3D


const SPEED = 5.0
const JUMP_VELOCITY = 4.5
const ROTATION_SPEED = 2.0 
var score: int = 0

func _ready():
	$CanvasLayer/Label.text = "Score: " + str(score)


func _physics_process(delta: float) -> void:
	# Add the gravity.
	if not is_on_floor():
		velocity += get_gravity() * delta

	# Handle jump.
	if Input.is_action_just_pressed("ui_accept") and is_on_floor():
		velocity.y = JUMP_VELOCITY
	if Input.is_action_pressed("move_left"):   # A
		rotate_y(-ROTATION_SPEED * delta)
	if Input.is_action_pressed("move_right"):  # D
		rotate_y(ROTATION_SPEED * delta)
	
	var direction := Vector3.ZERO
	if Input.is_action_pressed("move_forward"):   # W
		direction -= transform.basis.z
	if Input.is_action_pressed("move_back"):      # S
		direction += transform.basis.z
		
	direction = direction.normalized()

	velocity.x = direction.x * SPEED
	velocity.z = direction.z * SPEED
	
	var x = randf_range(-20, 20)
	var z = randf_range(-20, 20)
	
	move_and_slide()
	for i in range(get_slide_collision_count()):
		var collision = get_slide_collision(i)
		var collider = collision.get_collider()
		if collider.is_in_group("enemies"):
			score += 10
			$CanvasLayer/Label.text = "Score: " + str(score)
			print("Score:", score)
			global_transform.origin = Vector3(x, 2.995, z)
