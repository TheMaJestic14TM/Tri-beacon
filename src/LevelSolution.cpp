#include "LevelSolution.h"

#include <iostream>

#include "GameTypes.h"
#include "nlohmann/json.hpp"


namespace tri {
using namespace std;

LevelSolution::LevelSolution()
{
    LevelID = 0;
    SolutionID = 0;
}

bool LevelSolution::ValidateSolution(std::unique_ptr<Level> level_)
{
    for (int i = 0; i < Beacons.size(); ++i)
    {
        Beacon iBeacon = Beacons[i];
        CellPos cell = iBeacon.cell;
        if (!level_ || !level_->IsPathable(cell.x, cell.y)) {
            return false;
        }
        if (level_->At(cell.x, cell.y) == Tile::Hazard) {
            return false;
        }

        for (const Beacon& beacon : Beacons) {
            if (beacon.cell == cell && beacon.type == iBeacon.type) {
                return false;
            }
            if (beacon.type < 0 || beacon.type > 2) {
                return false;
            }
        }
    }
    return true;
}

bool LevelSolution::SaveSolution()
{
    try
    {
        nlohmann::json Solution;
        Solution["Level"] = LevelID;
        Solution["Solution"] = SolutionID;
        Solution["Beacons"];
        for (const Beacon& beacon : Beacons) 
        {
            nlohmann::json Beacon;
            Beacon["Type"] = beacon.type;
            Beacon["Cell"] = {beacon.cell.x, beacon.cell.y};
            Solution["Beacon"].push_back(Beacon);
        }
        string j = Solution.dump() + '\0';
        string fileTarget = "LevelSolution/LevelSolution" + to_string(LevelID) + to_string(SolutionID) + ".txt";
        bool success = SaveFileText(fileTarget.c_str(), j.data());
        if (!success)
        {
            std::filesystem::create_directory("LevelSolution");
            SaveFileText(fileTarget.c_str(), j.data());
        }
    }
    catch (const char* msg)
    {
        cout << msg << endl;
        return false;
    }
    return true;
}
// TODO: Add button to save and load solutions when youve entered a level
bool LevelSolution::LoadSolution(int iLevelID, int iBeaconID)
{
    try
    { 
        nlohmann::json Solution;
        string SolutionPlainText;
        string FileTarget = "LevelSolution/LevelSolution" + to_string(LevelID) + to_string(SolutionID) + ".txt";
        SolutionPlainText = LoadFileText(FileTarget.c_str());
        SolutionPlainText.erase(SolutionPlainText.size()-2);
        Solution = nlohmann::json::parse(SolutionPlainText);
    }
    catch (const char* msg)
    {
        cout << msg << endl;
        return false;
    }
    return true;
}
}
