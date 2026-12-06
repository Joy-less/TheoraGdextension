#include "godot_cpp/classes/file_access.hpp"
#include "godot_cpp/classes/resource_uid.hpp"
#include "godot_cpp/classes/resource_loader.hpp"

#include "resource_format_loader_theora.h"
#include "video_stream_theora.h"

PackedStringArray theora_gdextension::ResourceFormatLoaderTheora::_get_recognized_extensions() const {
	return { "theora" };
}

bool theora_gdextension::ResourceFormatLoaderTheora::_handles_type(const StringName &p_type) const {
	return p_type == SNAME_VideoStreamTheora || ClassDB::is_parent_class(p_type, SNAME_VideoStreamTheora);
}

String theora_gdextension::ResourceFormatLoaderTheora::_get_resource_type(const String &p_path) const {
	String extension = p_path.get_extension().to_lower();
	if (extension == "ogv") {
		return "VideoStreamTheora";
	}
	return "";
}

Variant theora_gdextension::ResourceFormatLoaderTheora::_load(const String &p_path, const String &p_original_path, bool p_use_sub_threads, int32_t p_cache_mode) const {
	Ref<VideoStreamTheora> theora_stream;
	theora_stream.instantiate();

	theora_stream->set_file(p_path);

	return theora_stream;
}
