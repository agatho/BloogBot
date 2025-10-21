#pragma once

#include "../Objects/WoWObject.hpp"
#include <vector>
#include <optional>
#include <memory>

// Forward declarations for Detour library
struct dtNavMesh;
struct dtNavMeshQuery;
struct dtQueryFilter;

namespace WoW::Navigation {

// Simple position for navigation
using NavPosition = Objects::Position;

// Pathfinding result
struct PathResult {
    bool success{false};
    std::vector<NavPosition> waypoints;
    float totalDistance{0.0f};
};

// Navigation mesh manager (singleton)
class PathFinder {
public:
    static PathFinder& Instance() {
        static PathFinder instance;
        return instance;
    }

    // Initialize the pathfinder with mmap files
    bool Initialize(const std::string& mmapPath) {
        m_mmapPath = mmapPath;
        // TODO: Load Detour navmesh from files
        // This requires porting the MMapManager from BloogBot
        return true;
    }

    // Calculate path from start to end
    [[nodiscard]] PathResult FindPath(const NavPosition& start,
                                     const NavPosition& end,
                                     uint32_t mapId) {
        PathResult result;

        // TODO: Implement actual pathfinding using Detour
        // For now, return straight line
        result.success = true;
        result.waypoints.push_back(start);
        result.waypoints.push_back(end);
        result.totalDistance = start.DistanceTo(end);

        return result;
    }

    // Check if there's a straight path (no obstacles)
    [[nodiscard]] bool HasStraightPath(const NavPosition& start,
                                      const NavPosition& end,
                                      uint32_t mapId) {
        // TODO: Use raycast on navmesh
        return true;
    }

    // Get random point near position
    [[nodiscard]] std::optional<NavPosition> GetRandomPointNear(
        const NavPosition& center,
        float radius,
        uint32_t mapId) {
        // TODO: Implement random point generation on navmesh
        return std::nullopt;
    }

    void Cleanup() {
        // TODO: Cleanup Detour resources
    }

private:
    PathFinder() = default;
    ~PathFinder() { Cleanup(); }

    PathFinder(const PathFinder&) = delete;
    PathFinder& operator=(const PathFinder&) = delete;

    std::string m_mmapPath;

    // Detour navigation mesh structures
    // These would be properly initialized when porting the Navigation code from BloogBot
    dtNavMesh* m_navMesh{nullptr};
    dtNavMeshQuery* m_navQuery{nullptr};
    dtQueryFilter* m_queryFilter{nullptr};
};

} // namespace WoW::Navigation
