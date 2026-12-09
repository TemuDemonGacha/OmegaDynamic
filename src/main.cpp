#include <Geode/Geode.hpp>

using namespace geode::prelude;

// Phase 1: foundation only. No UI, hooks or gameplay features yet.
$on_mod(Loaded) {
	log::info("Omega Dynamic v{} loaded", Mod::get()->getVersion().toVString());
}
