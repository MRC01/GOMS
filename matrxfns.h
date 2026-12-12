/* THIS IS THE FILE MATRXFNS.H
 * IT IS THE HEADER FOR THE MODULE THAT INCLUDES ALL THE MATRIX
 * MANIPULATION ROUTINES.  THE MODULE'S FILENAME IS 'MATRXFNS.C'
 */

void	Matr_Mult (Matrix, Matrix, Matrix),
		Vect_Matr (Vector, Matrix, Vector),
		Matr_Def (enum transform, double, Matrix),
		Matr_Zero (Matrix),
		Vect_Assign (Vector, Vector);
double	Dot_Prod (Vector, Vector),
		norm (Vector);

