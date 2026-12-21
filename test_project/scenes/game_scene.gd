extends Node2D

var step: Stepfile

@onready var lane1 := $PlayArea/Lane1 as Lane
@onready var lane2 := $PlayArea/Lane2 as Lane
@onready var lane3 := $PlayArea/Lane3 as Lane
@onready var lane4 := $PlayArea/Lane4 as Lane
@onready var chart := FileAccess.open("res://charts/Aggresor.sm", FileAccess.READ)

func _ready():
	step = Stepfile.get_stepfile_from_sm_file(chart)
	assert(step.charts.size() > 0)
	var actual_fr_chart := step.charts[0] as Chart #AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
	print(actual_fr_chart.bpm_changes)
	lane1.initialize(ChartIterator.create(actual_fr_chart))
	lane2.initialize(ChartIterator.create(actual_fr_chart))
	lane3.initialize(ChartIterator.create(actual_fr_chart))
	lane4.initialize(ChartIterator.create(actual_fr_chart))

