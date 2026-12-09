#include "account.hpp"

size_t usersize = 3;
size_t currentId = 0;
std::wstring currentStatus;
 
std::wstring* loginArr = new std::wstring[usersize]{ L"admin", L"adminsm", L"user2" };
std::wstring* passArr = new std::wstring[usersize]{ L"admin", L"adminsm", L"user2" };
std::wstring* statusArr = new std::wstring[usersize]{ L"Superadmin", L"Admin", L"user" };
size_t* userIdArr = new size_t[usersize]{0,1,2};

extern double* SalesArr = new double[usersize] {};
extern double* fineArr = new double[usersize] {};


size_t maxLogin = 12;
size_t minLogin = 5;
size_t maxPass = 14;
size_t minpass = 8;


bool isSetCreated;
std::unordered_set<wchar_t> loginSymbols;
std::unordered_set<wchar_t> passSymbols;


void ChangeAccount()
{
	std::wstring choose;
	if (isSetCreated)
	{
		CreateSet();
	}


	while (true)
	{
		system("cls");
		std::wcout << L"Редактирвоания склада\n";
		std::wcout << L"1 - Создать аккаунт\n";
		std::wcout << L"2 - Показать всех сотрпудников\n";
		std::wcout << L"3 - Изменить пароль\n";
		std::wcout << L"4 - Изменить уровни доступа\n";
		std::wcout << L"5 - Редактировать премии и штрафы сотрудников\n";
		std::wcout << L"6 - Удалить аккаунт\n";
		std::wcout << L"0 - Выход\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1")
		{
			CreateNewAccount();
		}
		else if (choose == L"2")
		{
			ShowUser(); system("pause");
		}
		else if (choose == L"3")
		{
			ChangeStatus();
		}
		else if (choose == L"4")
		{
			
		}
		else if (choose == L"5")
		{
			// to do
		}
		else if (choose == L"6")
		{
			deleteAccount();
		}
		else if (choose == L"0")
		{
			std::wcout << L"Выход из редактора аккаунтов";
			Sleep(1500);
			break;
		}
		else
		{
			Err();
		}
	}

}

void CreateNewAccount()
{
	std::wstring chooselogin, choosePass, chooseStatus, choose;
	while (true)
	{
		while (true)
		{
			system("cls");
			std::wcout << L"Введите логин нового пользавателя или \"exit\" для выхода\n";
			Getline(chooselogin);
			if (chooselogin == L"exit" || chooselogin == L"Exit")
			{
				std::wcout << L"Отмена создания новой учётной записи\n\n";
				Sleep(1500);
				return;
			}
			if (Checklogin(chooselogin))
			{
				break;
			}
		}
		while (true)
		{
			system("cls");
			std::wcout << L"Введите логин нового пользавателя или \"exit\" для выхода\n";
			Getline(choosePass);
			if (choosePass == L"exit" || choosePass == L"Exit")
			{
				std::wcout << L"Отмена создания новой учётной записи\n\n";
				Sleep(1500);
				return;
			}
			if (Checklogin(choosePass))
			{
				break;
			}
		}
		while (true)
		{
			system("cls");
			std::wcout << L"Введите роль ноовго сотрудника или \"exit' для выхода \n";
			std::wcout << L"1 - сотрудник\n";
			std::wcout << L"2 - Админ\n";
			Getline(choose);
			if (choose == L"1")
			{
				chooseStatus = L"User";
			}
			else if (choose == L"2")
			{
				std::wcout << L"Для создание админа введите пароль супер админа";
				Getline(choose);
				if (choose == passArr[0])
				{
					chooseStatus = L"admin";
					break;
				}
			}
			else
			{
				Err();
			}
		}
		while (true)
		{
			system("cls");
			std::wcout << L"Логин:" << chooselogin << L"\n";
			std::wcout << L"Пароль:" << chooselogin << L"\n";
			std::wcout << L"Роль:" << chooselogin << L"\n";
			std::wcout << L"Потвердите: \n1 - Да\n 2 - Нет" << chooselogin << L"\n";
			Getline(choose);
			if (choose == L"1")
			{
				ArrPushBack(userIdArr, usersize);
				ArrPushBack(loginArr, usersize);
				ArrPushBack(passArr, usersize);
				ArrPushBack(statusArr, usersize);
				ArrPushBack(SalesArr, usersize);
				ArrPushBack(fineArr, usersize);
				usersize++;

				userIdArr[usersize - 1] = usersize - 1;
				loginArr[usersize - 1] = chooselogin;
				passArr[usersize - 1] = choosePass;
				statusArr[usersize - 1] = chooseStatus;
				SalesArr[usersize - 1] = 0.0;
				fineArr[usersize - 1] = 0.0;
			}
			else if (choose == L"2")
			{
				std::wcout << L"Отмена создания учётной записи\n";
				Sleep(1500);
				break;
			}
		}
	}
}

void ShowUser(int mode)
{
	if (mode == 0)
	{
		system("cls");
		std::wcout << L"ID" << std::left << std::setw(maxLogin) << L"      Логин\t\t"
			<< std::setw(maxPass) << L"Пароль\t" << std::setw(statusArr[0].size() + 1)
			<< L"Роль\t" << L"Продажа\t" << L"Штрафы\n";
		for (size_t i = 0; i < usersize; i++)
		{
			std::wcout << userIdArr[i] << L"\t" << std::left << std::setw(maxLogin) << loginArr[i]
				<< L"\t" << std::setw(maxPass) << passArr[i] << L"\t" << std::setw(statusArr[0].size() + 1) 
				<< statusArr[i] << L"\t" << std::fixed << std::setprecision(2)
				<< SalesArr[i] << L"\t" << fineArr[i] << L"\n";
		}
	}
	else if (mode == 1)
	{
		system("cls");
		std::wcout << L"ID" << std::left << std::setw(maxLogin) << L"      Логин\t\t"
			<< std::setw(maxPass) << L"Пароль\t" << std::setw(statusArr[0].size() + 1)
			<< L"Роль\t" << L"Продажа\t" << L"Штрафы\n";
		for (size_t i = 1; i < usersize; i++)
		{
			std::wcout << userIdArr[i] << L"\t" << std::left << std::setw(maxLogin) << loginArr[i]
				<< L"\t" << std::setw(maxPass) << passArr[i] << L"\t" << std::setw(statusArr[0].size() + 1)
				<< statusArr[i] << L"\t" << std::fixed << std::setprecision(2)
				<< SalesArr[i] << L"\t" << fineArr[i] << L"\n";
		}
	}
}

void ChangePass()
{
	std::wstring chooseId, choose, currentPass, newPass, verifyPass;
	int id = 0;
	while (true)
	{
		if (currentStatus == L"SuperAdmin")
		{
			ShowUser();
		}
		else if (currentStatus == L"admin")
		{
			ShowUser(1);
		}
		else
		{
			std::wcerr << L"_CHANGE_PASS_ACCESS_ERROR_\n\n";
			Sleep(1500);
			return;
		}

		system("cls");
		std::wcout << L"Введите новый пароль и прошлый \"exit\" для выхода\n";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Отмена изменение пароля\n\n";
			Sleep(1500);
			return;
		}
		if (currentStatus == L"SuperAdmin" && Isnumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 1 || id > usersize - 1)
			{
				Err();
				continue;
			}
		}
		else
		{
			continue;
		}

		system("cls");
		std::wcout << L"Введите старый пароль: ";
		Getline(currentPass);
		std::wcout << L"Введите новый пароль: ";
		Getline(newPass);
		std::wcout << L"Потвердите пароль: ";
		Getline(verifyPass);

		if (currentPass == passArr[id] && CheckPass(newPass) && newPass == verifyPass)
		{
			while (true)
			{
				system("cls");
				std::wcout << passArr[id] << L"----->" << newPass << L"\n";
				std::wcout << L"Потверждать\n1 - да 2 - нет\n Ввод: ";
				Getline(choose);
				if (choose == L"1")
				{
					std::wcout << L"Успешно изменение пароля\n";
					passArr[id] = newPass;
					Sleep(1500);
					break;
				}
				else if (choose == L"2")
				{
					std::wcout << L"Отмена изменения пароля\n";
					Sleep(1500);
					break;
				}
				else
				{
					Err();
				}
			}
		}
	}
}

void ChangeStatus()
{
	std::wstring chooseId, choose, chooseStatus;
	int id = 0;

	while (true)
	{
		if (currentStatus != L"Superadmin")
		{
			std::wcout << L"У вас недостаточно полномочий\n\n";
			Sleep(1500);
			return;
		}
		ShowUser(1);
		{
			std::wcout << L"Введите ID или \"exit\" для выхода \nВвод: ";
			Getline(chooseId);
			if (chooseId == L"exit" || chooseId == L"Exit")
			{
				std::wcout << L"Завершение операции изменение цен\n\n";
				Sleep(1500);
				return;
			}
			else if (Isnumber(chooseId))
			{
				id = std::stoi(chooseId);
				if (id < 1 || id > usersize - 1)
				{
					Err();
				}
				else
				{
					system("cls");
					std::wcout << L"Введите роль ноовго сотрудника или \"exit' для выхода \n";
					std::wcout << L"1 - сотрудник\n";
					std::wcout << L"2 - Админ\n";
					Getline(choose);
					if (choose == L"1")
					{
						chooseStatus = L"User";
					}
					else if (choose == L"2")
					{
						std::wcout << L"Отмена изменение роли";
						Getline(choose);
						if (choose == passArr[0])
						{
							chooseStatus = L"admin";
							break;
						}
					}
					else
					{
						Err();
					}
				}
			}
		}
	}
}

void deleteAccount()
{
	std::wstring chooseId, choose, pass, verifypass;
	int id = 0;
	while (true)
	{
		ShowUser(1);
		system("cls");
		std::wcout << L"Введите логин админа или \"exit\" для выхода\n";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Отмена\n\n";
			Sleep(1500);
			return;
		}
		if (Isnumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 1 || id > usersize - 1)
			{
				Err();
			}
			else if (currentStatus != L"admin" && statusArr[id] == L"admin")
			{
				std::wcout << L"Вы не можете удалить другого админа\n";
				Sleep(1500);
			}
			else // z
			{
				std::wcout << L"Удалить пользователя\n" << loginArr[id] << L"\n";
				std::wcout << L"Введите свой пароль или \"exit\" для выхода \nВвод: ";
				Getline(pass);
				if (pass == L"exit" || pass == L"Exit")
				{
					std::wcout << L"Отмена удаления аккаунта\n\n";
					Sleep(1500);
					break;
				}
				std::wcout << L"Потвердите свой пароль: ";
				Getline(verifypass);


						if (pass == passArr[currentId] && pass == verifypass)
						{
							std::wcout << L"Удаление пользователя";
							for (size_t i = 0; i < 5; i++)
							{
								Sleep(600);
								std::wcout << L".";
							}
							Sleep(500);

							ArrDeleteByIndex(userIdArr, usersize, id);
							ArrDeleteByIndex(loginArr, usersize, id);
							ArrDeleteByIndex(passArr, usersize, id);
							ArrDeleteByIndex(statusArr, usersize, id);
							ArrDeleteByIndex(SalesArr, usersize, id);
							ArrDeleteByIndex(fineArr, usersize, id);
							usersize--;

							for (size_t i = id; i < usersize; i++)
							{
								userIdArr[i] = i;
							}
							if (currentId > id)
							{
								currentId - 1;
							}
								std::wcout << L"Аккаунт успешно удалён\n\n";
								Sleep(1500);
								return;
								if (usersize <= 1)
								{
									return;
								}
								break;
						}
						else
						{
							Err();
						}
					}
			}
		
		}
	}


void CreateSet()
{
	for (wchar_t i = L'0'; i <= L'9'; i++)
	{
		loginSymbols.insert(i);
	}	
	for (wchar_t i = L'A'; i <= L'Z'; i++)
	{
		loginSymbols.insert(i);
	}
	for (wchar_t i = L'a'; i <= L'z'; i++)
	{
		loginSymbols.insert(i);
	}
	for (wchar_t i = L'!'; i <= L'-'; i++)
	{
		passSymbols.insert(i);
	}
	isSetCreated = true;
}

bool Checklogin(const std::wstring& login)
{
	if (login.size() < minLogin || login.size() > maxLogin)
	{
		std::wcout << L"Ошибка длина логина допустима от " << minLogin << L" до " << maxLogin
			<< L" Символов\n";
		Sleep(1600);
		return false;
	}
	if (!IsNotname(login, loginArr, usersize))
	{ 
		std::wcout << L"такой пользователь уже создан\n\n";
		Sleep(1500);
		return false;
	}
	int count = 0;
	if (std::iswdigit(login[0]))
	{
		std::wcout << L"Логин не может начинатся с цифры\n";
		Sleep(1500);
		return false;
	}

	for (size_t i = 0; i < login.size(); i++)
	{
		if (loginSymbols.count(login[i]))
		{
			std::wcout << L"Недопустимые символы в логине\n";
			std::wcout << L"Допускаются: A-Z a-z 0-9";
			Sleep(1500);
			return false;
		}
		if (!std::iswdigit(login[i]) && count < 4)
		{
			count++;
		}

	}

	if (count < 4)
	{
		std::wcout << L"Слишком мало буквенных символов в логине минимум 4\n\n";
		Sleep(1500);
		return false;
	}
	else
	{
		return true;
	}
}

bool CheckPass(const std::wstring& pass)
{
		if (pass.size() < minpass || pass.size() > maxPass)
	{
		std::wcout << L"Ошибка длина пароля допустима от" << minpass << L" до " << maxPass
			<< L"Символов";
		Sleep(1600);
		return false;
	}


	int numberCount = 0, symbolCount = 0, letterCount = 0, letterApperCount = 0;

	for (size_t i = 0; i < pass.size(); i++)
	{
		if (passSymbols.count(pass[i]))
		{
			std::wcout << L"Недопустимые символы в логине\n";
			std::wcout << L"Допускаются: A-Z a-z 0-9 спец символы\n";
			Sleep(1500);
			return false;
		}
		if (std::iswdigit(pass[i]) && numberCount < 3)
		{
			numberCount++;
		}
		else if (pass[i] >= L'A' && pass[i] <= L'Z' && letterApperCount < 1)
		{
			letterApperCount++;
		}
		else if (pass[i] >= L'a' && pass[i] <= L'z' && letterApperCount < 3)
		{
			letterCount++;
		}
		else
		{
			symbolCount++;
		}

	}

	if (numberCount < 3 || letterApperCount < 1 || letterCount < 3 || symbolCount < 1)
	{
		std::wcout << L"Некоректный пароль, минимальное требование\n Цифры - 3"
		<< L"\n Нижний регистр букв - 4\n Вверхний регистр букв - 3 \n Спец символы - 1\n\n";
		Sleep(1500);
		return false;
	}
	else
	{
		return true;
	}
}
