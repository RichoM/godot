#include "register_types.h"

#include "GKDTree.h"

#include "core/object/class_db.h"

void initialize_gkdtree_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
	ClassDB::register_class<GKDTree>();
}

void uninitialize_gkdtree_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
	// Nothing to do here in this example.
}
