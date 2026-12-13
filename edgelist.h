/*
 * FILE: edgelist.h
 *
 * DEFINITIONS AND DECLARATIONS FOR THE EDGE LIST MODULE
*/

struct x {
	long	id;
	double	x1, z1,
			x2, z2,
			dz;
	struct x *next;
};

typedef
	struct x	e_lst_node;
typedef
	e_lst_node	*e_lst;


int	e_lst_add(e_lst *, e_lst),
	e_lst_del(e_lst *, long),
	e_lst_emp(e_lst),
	e_lst_chk(e_lst, long);

void	e_lst_fre(e_lst *),
		e_lst_print(e_lst);

e_lst	e_lst_next(e_lst);
