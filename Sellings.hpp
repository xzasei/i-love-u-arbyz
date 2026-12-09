#ifndef _SELLINGS_HPP_
#define _SELLINGS_HPP_

#include "storage.hpp";

extern size_t checksize;
extern size_t* idarrcheck;
extern std::wstring* namearrcheck;
extern size_t* countarrcheck;
extern double* pricearrcheck;
extern double* totalpricearrcheck;

extern double cashincome;
extern double noncashincome;
extern double cashbox;


void selling();

#endif // !_SELLINGS_HPP_