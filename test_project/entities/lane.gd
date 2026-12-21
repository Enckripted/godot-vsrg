class_name Lane
extends Node2D

@export var note_scene: PackedScene
@export var scroll_speed: float
@export var line_num: int

@onready var receptor := $Receptor as Polygon2D

var chart_iterator: ChartIterator
var time := -5.0

func spawn_note(hit_time: float):
	var note := note_scene.instantiate() as Note
	note.setup(time, hit_time)
	note.position += Vector2(0, -100)
	add_child(note)

func initialize(_chart_iterator: ChartIterator):
	chart_iterator = _chart_iterator

func _process(delta: float) -> void:
	if chart_iterator == null:
		return
	
	time += delta
	var line_time := chart_iterator.line_time()
	var scroll_time := receptor.position.y / scroll_speed
	print("Lane %f (%f/%f)" % [line_num, time, line_time-scroll_time])
	if time >= line_time - scroll_time:
		if chart_iterator.cur_note_line().get_notes()[line_num] != 0:
			spawn_note(line_time)
		chart_iterator.next()
