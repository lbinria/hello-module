#pragma once

#define SOL_ALL_SAFETIES_ON 1
#include <sol/sol.hpp>

// Salamesh core
#include <app_interface.h>
#include <script.h>
#include <input_states.h>
#include <models/model.h>
#include <models/volume_model.h>
#include <models/surface_model.h>
#include <renderers/line_renderer.h>
#include <element.h>

// Ultimaille
#include <ultimaille/all.h>
// ImGui
// #include <imgui.h>
// #include "imgui.h"
// #include "imgui_internal.h"

// Std
#include <iostream>

struct MyScript final : public Script {

	// Modify constructor body in order to
	// register your functions / types here... using sol2 lib
	MyScript(IApp &app, sol::state &lua) : Script(app) {
		
		auto hello_module = lua.create_table();
		lua["hello_module"] = hello_module;

		// Example, registering some functions to lua script
		hello_module.set_function("hello", &MyScript::hello, this);
		hello_module.set_function("bump", &MyScript::bump, this);
	}

	// TODO create a register function that need to be override

	void hello() {
		std::cout << "hello" << std::endl;
	}

	void bump() {
		if (!app.hasModels())
			return;
		
		auto &model = app.getCurrentModel().as<PolyModel>();
		
		auto &m = app.getCurrentModel().as<PolyModel>().getMesh();
		
		auto r = model.getRadius();
		const double scale = 0.01;
		for (auto &v : m.iter_vertices()) {
			double dx = rand() / static_cast<double>(RAND_MAX) * r * scale;
			double dy = rand() / static_cast<double>(RAND_MAX) * r * scale;
			double dz = rand() / static_cast<double>(RAND_MAX) * r * scale;
			m.points[v] += {dx, dy, dz};
		}

		model.push();
	}

};