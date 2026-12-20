extends Node2D

var step: Stepfile

@onready var chart := FileAccess.open("res://charts/Aggresor.sm", FileAccess.READ)

func _ready():
	step = Stepfile.get_stepfile_from_sm_file(chart)
