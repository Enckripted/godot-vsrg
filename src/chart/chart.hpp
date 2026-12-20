#pragma once

#include <vector>

#include "chart_measure.hpp"

class Chart {
private:
	std::vector<ChartMeasure> _measures;

public:
	auto measures() const {
		return _measures;
	}

	void add_measure(ChartMeasure measure);
};
