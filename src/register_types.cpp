#include "register_types.h"

#include "gdextension_interface.h"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/core/defs.hpp"
#include "godot_cpp/godot.hpp"
#include "godot_cpp/classes/resource_loader.hpp"

#include "video_stream_theora.h"
#include "resource_format_loader_theora.h"

using namespace godot;
using namespace theora_gdextension;

static Ref<ResourceFormatLoaderTheora> resource_format_loader_theora;

void initialize_theora_gdextension_module(ModuleInitializationLevel p_level) {
	if (p_level == MODULE_INITIALIZATION_LEVEL_SCENE) {
		GDREGISTER_CLASS(VideoStreamPlaybackTheora);
		GDREGISTER_CLASS(VideoStreamTheora);
		GDREGISTER_CLASS(ResourceFormatLoaderTheora);

		resource_format_loader_theora.instantiate();
		ResourceLoader::get_singleton()->add_resource_format_loader(resource_format_loader_theora, true);
	}
}

void uninitialize_theora_gdextension_module(ModuleInitializationLevel p_level) {
	if (p_level == MODULE_INITIALIZATION_LEVEL_SCENE) {
		ResourceLoader::get_singleton()->remove_resource_format_loader(resource_format_loader_theora);
		resource_format_loader_theora.unref();
	}
}

extern "C" {
// Initialization
GDExtensionBool GDE_EXPORT theora_gdextension_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
	GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);
	init_obj.register_initializer(initialize_theora_gdextension_module);
	init_obj.register_terminator(uninitialize_theora_gdextension_module);
	init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

	return init_obj.init();
}
}
