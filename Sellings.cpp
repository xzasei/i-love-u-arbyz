#include "Sellings.hpp"

 size_t checksize = 0;
 size_t* idarrcheck = nullptr;
 std::wstring* namearrcheck = nullptr;
 size_t* countarrcheck = nullptr;
 double* pricearrcheck = nullptr;
 double* totalpricearrcheck = nullptr;

 double cashincome = 0.0;
 double noncashincome = 0.0;
 double cashbox = rand() % 7000 + 5000;

void selling()
{
	std::wstring chooseId, chooseCount;
	size_t count = 0;
	int id = 0;
	bool sellingarbyz = false;



	while (true)
	{
		ShowStorage();
		std::wcout << L"Введите id товара или \"exit\" для выхода \nВвод: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit" && !sellingarbyz)
		{
			std::wcout << L"Выход их покупок\n\n";
			Sleep(1500);
			break;
		}
		else if (chooseId == L"exit" || chooseId == L"Exit")
		{
			// to do
		}
		else if (Isnumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;
			if (id < 0 || id > sizeSt - 1)
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите кол-во товара или \"0\" для другого товара \nВвод: ";
				Getline(chooseCount);
				if (chooseCount == L"0")
				{
					std::wcout << L"Выход их покупок\n\n";
					Sleep(1500);
					break;
				}
					else if (Isnumber(chooseCount))
					{
						count = std::stoull(chooseCount);
						if (count < 1 || count > countArr[id])
						{
							std::wcout << L"Ошибка кол-ва. осталось на складе" << countArr[id] << L"\n";
							Sleep(1500);
						}
						else
						{
							int checkid = isNotname(id, idarrcheck, checksize);
						if (checkid < 1)
						{

						}
						else
						{
							countarrcheck[checkid] += count;
							totalpricearrcheck[checkid] += count + priceArr[id];
							countArr[id] -= count;
						
						}
						if (selling)
						{
							 = true;
						}
						std::wcout << L"Ваш товар добавлен в корзину\n";
						Sleep(1500);
					}
				}
			}
		}
	}
}
