#include "chart_iterator.hpp"

#include <godot_cpp/core/class_db.hpp>
#include <limits>

void ChartIterator::_bind_methods() {
	godot::ClassDB::bind_static_method("ChartIterator", godot::D_METHOD("create", "chart"), &ChartIterator::create);

	godot::ClassDB::bind_method(godot::D_METHOD("get_chart"), &ChartIterator::get_chart);
	godot::ClassDB::bind_method(godot::D_METHOD("set_chart", "chart"), &ChartIterator::set_chart);
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::OBJECT, "chart"), "set_chart", "get_chart");

	godot::ClassDB::bind_method(godot::D_METHOD("get_time"), &ChartIterator::get_time);
	godot::ClassDB::bind_method(godot::D_METHOD("set_time", "time"), &ChartIterator::set_time);
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::FLOAT, "time"), "set_time", "get_time");

	godot::ClassDB::bind_method(godot::D_METHOD("get_measure"), &ChartIterator::get_measure);
	godot::ClassDB::bind_method(godot::D_METHOD("set_measure", "measure"), &ChartIterator::set_measure);
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::INT, "measure"), "set_measure", "get_measure");

	godot::ClassDB::bind_method(godot::D_METHOD("get_line"), &ChartIterator::get_line);
	godot::ClassDB::bind_method(godot::D_METHOD("set_line", "line"), &ChartIterator::set_line);
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::INT, "line"), "set_line", "get_line");

	godot::ClassDB::bind_method(godot::D_METHOD("cur_measure"), &ChartIterator::cur_measure);
	godot::ClassDB::bind_method(godot::D_METHOD("cur_note_line"), &ChartIterator::cur_note_line);
	godot::ClassDB::bind_method(godot::D_METHOD("is_at_end"), &ChartIterator::is_at_end);
	godot::ClassDB::bind_method(godot::D_METHOD("line_time"), &ChartIterator::line_time);
	godot::ClassDB::bind_method(godot::D_METHOD("next"), &ChartIterator::next);
}

ChartIterator::ChartIterator() {
	_time = 0.0;
	_measure = 0;
	_line = 0;
}

ChartIterator::ChartIterator(godot::Ref<Chart> chart) {
	_chart = chart;
	_time = 0.0;
	_measure = 0;
	_line = 0;
}

godot::Ref<ChartIterator> ChartIterator::create(godot::Ref<Chart> chart) {
	return memnew(ChartIterator(chart));
}

godot::Ref<Chart> ChartIterator::get_chart() const {
	return _chart;
}

void ChartIterator::set_chart(godot::Ref<Chart> chart) {
	_chart = chart;
}

double ChartIterator::get_time() const {
	return _time;
}

void ChartIterator::set_time(double time) {
	_time = time;
}

int ChartIterator::get_measure() const {
	return _measure;
}

void ChartIterator::set_measure(int measure) {
	_measure = measure;
}

int ChartIterator::get_line() const {
	return _line;
}

void ChartIterator::set_line(int line) {
	_line = line;
}

godot::Ref<ChartMeasure> ChartIterator::cur_measure() {
	if (_chart.is_null() || _measure >= static_cast<int>(_chart->measures().size()))
		return memnew(ChartMeasure);
	return _chart->measures()[_measure];
}

godot::Ref<NoteLine> ChartIterator::cur_note_line() {
	if (is_at_end())
		return memnew(NoteLine);
	return cur_measure()->note_lines()[_line];
}

bool ChartIterator::is_at_end() {
	if (_chart.is_null() || _measure >= static_cast<int>(_chart->measures().size()))
		return true;
	const godot::Ref<ChartMeasure> measure = _chart->measures()[_measure];
	return measure.is_null() || _line >= static_cast<int>(measure->note_lines().size());
}

double ChartIterator::line_time() {
	if (is_at_end())
		return std::numeric_limits<double>::max();
	return _time + cur_measure()->get_line_time(_line);
}

void ChartIterator::next() {
	_time += cur_measure()->get_line_time(_line);
	_line++;
	if (_measure < static_cast<int>(_chart->measures().size())) {
		const godot::Ref<ChartMeasure> measure = _chart->measures()[_measure];
		if (!measure.is_null() && _line >= static_cast<int>(measure->note_lines().size())) {
			_line = 0;
			_measure++;
		}
	}
}
