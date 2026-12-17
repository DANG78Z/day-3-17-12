#include "SearchModule.h"

namespace SearchModule {
    std::vector<Device> findByDepartment(const std::vector<Device>& list, const std::string& dept) {
        std::vector<Device> result;
        for (const auto& device : list) {
            if (device.department == dept) {
                result.push_back(device);
            }
        }
        return result;
    }

    std::vector<Device> getBrokenDevices(const std::vector<Device>& list) {
        std::vector<Device> result;
        for (const auto& device : list) {
            if (!device.isWorking) {
                result.push_back(device);
            }
        }
        return result;
    }
}
