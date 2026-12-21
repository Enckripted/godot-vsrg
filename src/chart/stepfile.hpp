#pragma once

#include "chart.hpp"
#include "stepfile_headers.hpp"

#include <godot_cpp/classes/file_access.hpp>
#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/variant/array.hpp>

namespace godot {
class Stepfile : public RefCounted {
	GDCLASS(Stepfile, RefCounted)
private:
	Ref<StepfileHeaders> _headers;
	std::vector<Ref<Chart>> _charts;
	String _bpms;

protected:
	static void _bind_methods();

public:
	Stepfile();
	~Stepfile();

	Ref<StepfileHeaders> get_headers() const;
	godot::Array get_charts() const;
	String get_bpms() const;
	void set_bpms(String bpms);
	static Ref<Stepfile> GetStepfileFromSmFile(Ref<FileAccess> file);
};
} //namespace godot
