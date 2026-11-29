#pragma once
#include "GameTypes.h"
#include "Level.h"

namespace tri {
class LevelSolution
{
public:
    LevelSolution();

    std::vector<tri::Beacon> GetBeacons() const { return Beacons; }
    
    bool ValidateSolution(std::unique_ptr<tri::Level> level_);
    bool SaveSolution();
    bool LoadSolution(int iLevelID, int iBeaconID);
private:
    // Level int;
    // Solution int;
    // Beacons [
    //      Position CellPos
    //      Type int
    // ]
    
    int LevelID;
    int SolutionID;
    std::vector<Beacon> Beacons;
};
}
