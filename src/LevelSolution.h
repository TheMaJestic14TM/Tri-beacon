#pragma once
#include "GameTypes.h"
#include "Level.h"

namespace tri {
struct sBeacon // Beacon blueprint, used for storing beacon data in files
{
    CellPos cell; 
    int type;
};
class LevelSolution
{
public:
    LevelSolution();

    std::vector<sBeacon> GetBeacons() const { return Beacons; }
    void SetBeacons(const std::vector<Beacon>& beacons);
    
    void SetLevelID(int nLevelID) { LevelID = nLevelID; }
    void SetSolutionID(int nSolutionID) { SolutionID = nSolutionID; }
    bool ValidateSolution(Level* level_);
    bool SaveSolution();
    bool LoadSolution(int iLevelID, int iSolutionID);
    void DeleteSolution();
private:
    
    int LevelID;
    int SolutionID;
    std::vector<sBeacon> Beacons;
};
}
