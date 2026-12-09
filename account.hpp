#ifndef _ACCOUNT_HPP_
#define _ACCOUNT_HPP_
#include "ServiceFunction.hpp"

extern size_t usersize;
extern size_t currentId;
extern std::wstring currentStatus;


extern std::wstring* loginArr;
extern std::wstring* passArr;
extern std::wstring* statusArr;
extern size_t* userIdArr;
extern double* SalesArr;
extern double* fineArr;

extern size_t maxLogin;
extern size_t minLogin;
extern size_t maxPass;
extern size_t minpass;

extern bool isSetCreated;
extern std::unordered_set<wchar_t> loginSymbols;
extern std::unordered_set<wchar_t> passSymbols;

void ChangeAccount();
void CreateNewAccount();
void ShowUser(int mode = 0);
void ChangePass();
void ChangeStatus();
void deleteAccount();


void CreateSet();
bool Checklogin(const std::wstring& login);
bool CheckPass(const std::wstring& pass);



#endif // !_ACCOUNT_HPP_