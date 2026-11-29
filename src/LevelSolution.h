#pragma once
#include "GameTypes.h"
#include "Level.h"

namespace tri {
/**
 * @brief Used for storing a simplified version of beacons, used only for storing within a solution. 
 */
struct sBeacon 
{
    CellPos cell; 
    int type;
};

/**
 * @brief A solution for a level
 * @details A class for saving and loading a solution into an object that can be loaded into a compatible level. Compatible JSON files can be loaded into any solution object, allowing you to store nearly endless solutions if implemented. A solution is simply a list of beacons and their placements.
 */
class LevelSolution
{
public:
    /**
     * @brief Empty constructor, sets level and solution id to 0
     */
    LevelSolution();

    /**
     * @brief Returns a list of all beacons 
     * @return Beacons
     */
    std::vector<sBeacon> GetBeacons() const { return Beacons; }

    /**
     * @brief Sets the beacons of the solution before saving
     * @param beacons A list of beacons. Inserts all the data from said beacons as sBeacons into the Beacons variable
     */
    void SetBeacons(const std::vector<Beacon>& beacons);

    /**
     * @brief Sets the level ID of the solution
     * @param nLevelID The level ID of the solution
     */
    void SetLevelID(int nLevelID) { LevelID = nLevelID; }
    /**
     * @brief Sets the solution ID of the solution
     * @param nSolutionID 
     */
    void SetSolutionID(int nSolutionID) { SolutionID = nSolutionID; }
    /**
     * @brief validates the solution on level data passed into the function
     * @param level_ Level data that is passed into the function. Useful in case the solution data has been tampered with outside of the game
     * @return true if the level is valid, false if not
     */
    bool ValidateSolution(Level* level_);
    /**
     * @brief Saves the solution to a JSON file
     * @return true if saving was a success, false if not
     */
    bool SaveSolution();
    /**
     * @brief Loads the solution into the LevelSolution object
     * @details NOTE: Loading the solution does not check if the solution is valid, only if the file can be loaded, and if the text can be read.
     * @param iLevelID 
     * @param iSolutionID 
     * @return true if succesfull, false if not. 
     */
    bool LoadSolution(int iLevelID, int iSolutionID);
private:
    
    int LevelID;
    int SolutionID;
    std::vector<sBeacon> Beacons;
};
}
