#include "chart.hpp"
#include "chart_measure.hpp"

#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/ref_counted.hpp>

class ChartIterator : public godot::RefCounted {
	GDCLASS(ChartIterator, godot::RefCounted)
private:
	godot::Ref<Chart> _chart;
	double _time;
	int _measure;
	int _line;

protected:
	static void _bind_methods();

public:
	ChartIterator();
	ChartIterator(godot::Ref<Chart> chart);

	static godot::Ref<ChartIterator> create(godot::Ref<Chart> chart);

	godot::Ref<Chart> get_chart() const;
	void set_chart(godot::Ref<Chart> chart);
	double get_time() const;
	void set_time(double time);
	int get_measure() const;
	void set_measure(int measure);
	int get_line() const;
	void set_line(int line);

	//supports out of bounds indexing in order to make game logic easier
	godot::Ref<ChartMeasure> cur_measure();
	//also supports out of bounds indexing in order to make game logic easier
	godot::Ref<NoteLine> cur_note_line();
	bool is_at_end();

	double line_time();
	void next();
};
