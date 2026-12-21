class_name Note
extends Node2D

@export var goal_y: float
# measured in units per second of time
@export var scroll_speed: float

var start_time: float
var end_time: float

var time: float

func get_pos() -> Vector2:
	return Vector2(position.x, goal_y - (end_time - time) * scroll_speed)

func setup(_start_time: float, _end_time: float):
	start_time = _start_time
	end_time = _end_time

func _ready() -> void:
	time = start_time
	position = get_pos()

func _process(delta: float) -> void:
	time += delta
	position = get_pos()
	if position.y > 1000:
		queue_free()
