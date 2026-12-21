#include "chart.hpp"

#include <godot_cpp/core/class_db.hpp>

void Chart::_bind_methods() {
	godot::ClassDB::bind_method(godot::D_METHOD("get_measures"), &Chart::get_measures);
	godot::ClassDB::bind_method(godot::D_METHOD("add_measure", "measure"), &Chart::add_measure);
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::ARRAY, "measures"), "", "get_measures");
}

godot::Array Chart::get_measures() const {
	godot::Array result;
	for (const godot::Ref<ChartMeasure> &measure : _measures)
		result.append(measure);
	return result;
}

void Chart::add_measure(godot::Ref<ChartMeasure> measure) {
	_measures.push_back(measure);
}
