#ifndef GILNEAS_RIDE_PATH_H
#define GILNEAS_RIDE_PATH_H
#include <cmath>
#include <cstdint>
#include <map>

namespace GilneasRidePath
{
    struct Point { float x, y, z; };
    using Snapshot = std::map<std::uint32_t, Point>;

    template<class Path> Snapshot Copy(Path const& source)
    {
        Snapshot result;
        for (auto const& node : source)
        {
            // Never retain DB pointers.
            if (!node.second || !std::isfinite(node.second->x) ||
                !std::isfinite(node.second->y) || !std::isfinite(node.second->z))
                return {};
            result.emplace(node.first, Point{node.second->x,node.second->y,node.second->z});
        }

        // A ride indexes points 1..N. Reject gaps instead of recursively searching a huge invalid point-ID range.
        // Check the sorted copy: the source is an unordered_map and iterates in any order (reversed with libstdc++).
        std::uint32_t expected = 1;
        for (auto const& node : result)
            if (node.first != expected++)
                return {};
        return result;
    }
}
#endif
