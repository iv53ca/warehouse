/**
 * @file cloudCoordinateOperations.h
 * @author Artem Akimov (artem.akimov@luftera.ru)
 * @brief suboptimal, but human understandable class for matrix transformations
 * @version 0.1
 * @date 03-11-2022
 * 
 * @copyright Copyright (c) 2022 Luftera
 * 
 */



#ifndef CLOUDCOORDINATEOPTIMISATION_GUARD
#define CLOUDCOORDINATEOPTIMISATION_GUARD

/**
 * @brief class for matrix transformations
 * 
 */
class rotationUnit
{
public:

	double rollMat[3][3];/**< 3 by 3 matrix for roll rotation */
	double pitchMat[3][3];/**< 3 by 3 matrix for pitch rotation */
	double yawMat[3][3];/**< 3 by 3 matrix for yaw rotation */

	double multiplicationMat[3][3];/**< final 3 by 3 matrix for combined rotation by all 3 angles */

	/**
	 * @brief Set the Pitch rotation matrix
	 * 
	 * @param pitch pitch angle in [deg]
	 */
	void setPitchMatrix(double pitch);

	/**
	 * @brief Set the Roll rotation matrix
	 * 
	 * @param roll roll angle in [deg]
	 */
	void setRollMatrix(double roll);

	/**
	 * @brief Set the Yaw rotation matrix
	 * 
	 * @param yaw yaw angle in [deg]
	 */
	void setYawMatrix(double yaw);

	/**
	 * @brief multiplication of all rotation angles matrices
	 * 
	 * after all angle matrices set-ed, they are multiplied in to one
	 * transponation matrix (multiplication order is important)
	 */
	void multiply();



	/**
	 * @brief multiplication of coordinate vector and transponation matrix
	 * 
	 * @param X reference to x coordinate in vector that gets changed
	 * @param Y reference to y coordinate in vector that gets changed
	 * @param Z reference to z coordinate in vector that gets changed
	 */
	void finalMultiply( double& X, double& Y, double& Z);

	/**
	 * @brief Construct a new rotation Unit object
	 * 
	 */
	rotationUnit();

	/**
	 * @brief Construct a new rotation Unit object by angles
	 * 
	 * @param roll roll angle in [deg]
	 * @param pitch pitch angle in [deg]
	 * @param yaw yaw angle in [deg]
	 */
	rotationUnit(double roll, double pitch, double yaw);

	~rotationUnit();


};



//for now looks good .. ? .. Yos

void coordinateRotate(	double &x,
						double &y, 
						double &z, 

						rotationUnit &rotate
				);

void coordinateShift(	double& x,
						double& y,
						double& z,

						double deltaX,
						double deltaY,
						double deltaZ
					);

bool coordinateCut(		double x,
						double y,
						double z,

						double lowX,
						double highX,

						double lowY,
						double highY,

						double lowZ,
						double highZ
					);




#endif //CLOUDCOORDINATEOPTIMISATION_GUARD