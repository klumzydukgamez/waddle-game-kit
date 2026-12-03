/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "wgk.h"

#include <cstdlib>
#include <cstdio>

#include <emscripten/console.h>

#define WGK_CLASS(ClassName, ParentClass)                             \
public:                                                               \
	static std::uint64_t static_type() {                              \
		static const std::uint64_t id = ::wgk::hash_str(#ClassName);  \
		return id;                                                    \
	}                                                                 \
	std::uint64_t get_type() const override { return static_type(); } \
	bool is_a(std::uint64_t id) const override {                      \
		return id == static_type() || ParentClass::is_a(id);          \
	}                                                                 \
                                                                      \
private:                                                              \
	using super = ParentClass;

struct state {
	wgk::fixed_arena<1024> frameArena;
	wgk::fixed_arena<1024> multiFrameArena;
	wgk::fixed_arena<1024> levelArena;
	wgk::fixed_arena<1024> instanceArena;
	wgk::fixed_arena<1024> diskArena;

	wgk::object_pool<> pool{{&frameArena, &multiFrameArena, &levelArena, &instanceArena, &diskArena}};
};

class test_object : public wgk::object {
	WGK_CLASS(test_object, object)

public:
	void on_create() override {
		a++;
	}

private:
	friend int main(int argc, char* argv[]);

	int a = 0;
};

int main(int argc, char* argv[]) {

	void* mem = malloc(sizeof(state));
	if (!mem) {
		return 1;
	}

	auto* g_state = new (mem) state();

	wgk::object_handle testHandle = g_state->pool.create<test_object>(wgk::object_lifetime::disk_persistent, "test-object");
	if (!testHandle) {
		emscripten_console_error("Failed to create object handle.");
	}

	test_object* testObject = g_state->pool.get<test_object>(testHandle);
	if (!testObject) {
		emscripten_console_error("Failed to get object.");
	}

	char buf[256];
	std::snprintf(buf, sizeof(buf), "%d", testObject->a);
	emscripten_console_log(buf);

	std::snprintf(buf, sizeof(buf), "%lu", g_state->diskArena.get_usage());
	emscripten_console_log(buf);

	std::snprintf(buf, sizeof(buf), "%lu", sizeof(test_object));
	emscripten_console_log(buf);

	g_state->pool.flush(wgk::object_lifetime::disk_persistent);

	testObject = g_state->pool.get<test_object>(testHandle);
	if (!testObject) {
		emscripten_console_error("Failed to get object.");
	}

	std::snprintf(buf, sizeof(buf), "%p", testObject);
	emscripten_console_log(buf);

	testObject->a++;

	g_state->~state();
	free(g_state);

	return 0;
}
