#include "project_settings.hpp"

#include <algorithm>
#include <any>

#include "util/util.hpp"

SettingsDescriptor* getDescriptor(const std::string& registryName) {
    const auto it = std::ranges::find_if(runtimeRegistry,
        [&registryName](const SettingsDescriptor& entry) {
            return entry.s_registryName == registryName;
        }
    );

    if (it != runtimeRegistry.end()) {
        return &(*it);
    }

    return nullptr;
}

namespace ProjectSettings {
    template<typename T>
    std::optional<T> get(const std::string& registryName) {
        auto* descriptor = getDescriptor(registryName);

        if (!descriptor)
            return std::nullopt;

        const auto* value = std::any_cast<T>(&descriptor->s_value);

        if (!value)
            return std::nullopt;

        return *value;
    }

    void set(const std::string& registryName, const SettingsDescriptor& _descriptor) {
        auto* descriptor = getDescriptor(registryName);

        if (!descriptor) {
            runtimeRegistry.push_back(_descriptor);
            descriptor = &runtimeRegistry.back();
        }
        else if (typeid(descriptor->s_value.value) != typeid(_descriptor.s_value.value)) {
            Util::Log::warning("Type mismatch when setting: " + registryName);
            return;
        }
        else {
            descriptor->s_value = _descriptor.s_value;
        }

        engineBus.emit(descriptor->s_registryName, SettingsChangedEvent(descriptor->s_registryName));
    }
}
