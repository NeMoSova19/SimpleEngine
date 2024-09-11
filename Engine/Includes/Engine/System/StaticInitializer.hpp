#pragma once

struct Initializer {
	Initializer(auto func) {
		func();
	}
};