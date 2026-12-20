#pragma once

#include <vector>

#include "measure.hpp"

class Chart {
private:
	std::vector<Measure> _measures;
public:
	auto measures() const{
		return _measures;
	}
};
