#include "register_types.h"

#include "gdextension_interface.h"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/core/defs.hpp"
#include "godot_cpp/godot.hpp"
#include "godot_cpp/classes/resource_loader.hpp"
#include "godot_cpp/classes/movie_writer.hpp"

#include "video_stream_theora_ext.h"
#include "resource_format_loader_theora_ext.h"
#ifdef ENABLE_MOVIE_WRITER_THEORA_EXT
#include "editor/movie_writer_theora_ext.h"
#endif

using namespace godot;
using namespace theora_gdextension;

static Ref<ResourceFormatLoaderTheoraExt> resource_format_loader_theora_ext;
#ifdef ENABLE_MOVIE_WRITER_THEORA_EXT
static MovieWriterTheoraExt *writer_theora_ext = nullptr;
#endif

void initialize_theora_gdextension_module(ModuleInitializationLevel p_level) {
	if (p_level == MODULE_INITIALIZATION_LEVEL_SERVERS) {
#ifdef ENABLE_MOVIE_WRITER_THEORA_EXT
		writer_theora_ext = memnew(MovieWriterTheoraExt);
		MovieWriter::add_writer(writer_theora_ext);
#endif
	}

	if (p_level == MODULE_INITIALIZATION_LEVEL_SCENE) {
		GDREGISTER_CLASS(VideoStreamPlaybackTheoraExt);
		GDREGISTER_CLASS(VideoStreamTheoraExt);
		GDREGISTER_CLASS(ResourceFormatLoaderTheoraExt);

		resource_format_loader_theora_ext.instantiate();
		ResourceLoader::get_singleton()->add_resource_format_loader(resource_format_loader_theora_ext, true);
	}
}

void uninitialize_theora_gdextension_module(ModuleInitializationLevel p_level) {
	if (p_level == MODULE_INITIALIZATION_LEVEL_SCENE) {
		ResourceLoader::get_singleton()->remove_resource_format_loader(resource_format_loader_theora_ext);
		resource_format_loader_theora_ext.unref();
	}

	if (p_level == MODULE_INITIALIZATION_LEVEL_SERVERS) {
#ifdef ENABLE_MOVIE_WRITER_THEORA_EXT
		memdelete(writer_theora_ext);
		writer_theora_ext = nullptr;
#endif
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
