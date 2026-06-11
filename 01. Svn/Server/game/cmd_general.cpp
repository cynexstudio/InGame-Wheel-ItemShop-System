# Add

#ifdef ENABLE_ITEMSHOP
ACMD(do_ishop)
{
	std::vector<std::string> vecArgs;
	split_argument(argument, vecArgs);
	if (vecArgs.size() < 2) { return; }
	else if (vecArgs[1] == "data")
	{
		if (ch->GetProtectTime("itemshop.load") == 1)
			return;
		ch->SetProtectTime("itemshop.load", 1);
		if (vecArgs.size() < 3) { return; }
		int updateTime;
		str_to_number(updateTime, vecArgs[2].c_str());
		CHARACTER_MANAGER::Instance().LoadItemShopData(ch, CHARACTER_MANAGER::Instance().GetItemShopUpdateTime() != updateTime);
	}
	else if (vecArgs[1] == "log")
	{
		if (ch->GetProtectTime("itemshop.log") == 1)
			return;
		ch->SetProtectTime("itemshop.log", 1);

		CHARACTER_MANAGER::Instance().LoadItemShopLog(ch);
	}
	else if (vecArgs[1] == "buy")
	{
		if (vecArgs.size() < 4) { return; }
		int itemID;
		str_to_number(itemID, vecArgs[2].c_str());
		int itemCount;
		str_to_number(itemCount, vecArgs[3].c_str());
		if(itemCount < 1 || itemCount > 20)
			return;
		CHARACTER_MANAGER::Instance().LoadItemShopBuy(ch, itemID, itemCount);
	}
	else if (vecArgs[1] == "wheel")
	{
		if (vecArgs.size() < 3) { return; }
		else if (vecArgs[2] == "start")
		{
			if (vecArgs.size() < 4) { return; }
			BYTE ticketType;
			if (!str_to_number(ticketType, vecArgs[3].c_str()))
				return;
			if (ticketType > 1)
				return;
			else if (ch->GetProtectTime("WheelWorking") != 0)
			{
				ch->ChatPacket(CHAT_TYPE_INFO, "998");
				return;
			}
			if(ch->GetExchange())
			{
				ch->ChatPacket(CHAT_TYPE_INFO, "You can't do it with exchange!");
				return;
			}
			ch->SetExchangeTime();//give 10sec block
			if (ticketType == 0)
			{
				if (ch->CountSpecifyItem(80013) <= 0)
				{
					ch->ChatPacket(CHAT_TYPE_INFO, "996");
					return;
				}
				ch->RemoveSpecifyItem(80013, 1);
			}
			else if (ticketType == 1)
			{
				long long dragonCoin = ch->GetDragonCoin();
				if(dragonCoin-5 < 0)
				{
					ch->ChatPacket(CHAT_TYPE_INFO, "997");
					return;
				}
				ch->SetDragonCoin(dragonCoin-5);
				ch->ChatPacket(CHAT_TYPE_COMMAND, "SetDragonCoin %lld", dragonCoin - 5);
				BYTE subIndex = ITEMSHOP_LOG_ADD;
				DWORD accountID = ch->GetDesc()->GetAccountTable().id;
				char playerName[CHARACTER_NAME_MAX_LEN+1];
				char ipAdress[16];
				strlcpy(playerName,ch->GetName(),sizeof(playerName));
				strlcpy(ipAdress,ch->GetDesc()->GetHostName(),sizeof(ipAdress));
				db_clientdesc->DBPacketHeader(HEADER_GD_ITEMSHOP, ch->GetDesc()->GetHandle(), sizeof(BYTE)+sizeof(DWORD)+sizeof(playerName)+sizeof(ipAdress));
				db_clientdesc->Packet(&subIndex, sizeof(BYTE));
				db_clientdesc->Packet(&accountID, sizeof(DWORD));
				db_clientdesc->Packet(&playerName, sizeof(playerName));
				db_clientdesc->Packet(&ipAdress, sizeof(ipAdress));

				if (ch->GetProtectTime("itemshop.log") == 1)
				{
					char       timeText[21];
					time_t     now = time(0);
					struct tm  tstruct = *localtime(&now);
					strftime(timeText, sizeof(timeText), "%Y-%m-%d %X", &tstruct);
					ch->ChatPacket(CHAT_TYPE_COMMAND, "ItemShopAppendLog %s %d %s %s 1 1 5", timeText, time(0), playerName, ipAdress);
				}
			}
			// Important items
			std::vector<std::pair<long, long>> m_important_item = {
				{50300,1},
				{51501,1},
				{51502,1},
				{50619,1},
				{39115,1},
				{39105,1},
			};

			// normal items
			std::map<std::pair<long, long>, int> m_normal_item = {
				{{71228,1},30},
				 {{71243,1},30},
				 {{83028,1},30},
				 {{83030,1},30},
				 {{78001,1},30},
				 {{78002,1},30},
				 {{71072,1},30},
				 {{71025,1},30},
				 {{70508,1},30},
				 {{66001,1},30},
				 {{66002,1},30},
				 {{66003,1},30},
				 {{66004,1},30},
				 {{66005,1},30},
				 {{66006,1},30},
				 {{66007,1},30},
				 {{66008,1},30},
				 {{50923,1},30},
				 {{50921,1},30},
				 {{50310,1},30},
				 {{50124,1},30},
				 {{50036,1},30},
				 {{50269,1},30},
				 {{50270,1},30},
				 {{50527,1},30},
				 {{50617,1},30},
				 {{50619,1},30},
				 {{50616,1},30},
				 {{50638,1},30},
				 {{50615,1},30},
				 {{50618,1},30},
				 {{39115,1},30},
				 {{39110,1},30},
				 {{39111,1},30},
				 {{39112,1},30},
				 {{39105,1},30},
				 {{39106,1},30},
				 {{39107,1},30},
				 {{39108,1},30},
				 {{39119,1},30},
				 {{39120,1},30},
				 {{39118,1},30},
				 {{50330,1},30},
				 {{50331,1},30},
				 {{50332,1},30},
				 {{83030,1},30},
				 {{83031,1},30},
				 {{83032,1},30},
				 {{83033,1},30},
				 {{83034,1},30},
				 {{83035,1},30},
				 {{83036,1},30},
				 {{83037,1},30},
				 {{72351,1},30},
				 {{100400,1},30},
				 {{83040,1},30},
				 {{100700,1},30},
				 {{100500,1},30},
				 {{72735,1},30},
				 {{83044,1},30},
				 {{83045,1},30},
				 {{83046,1},30},
				 {{83047,1},30},
				 {{83048,1},30},
				 {{100101,1},30},
			};

			std::vector<std::pair<long, long>> m_send_items;
			if (m_important_item.size())
			{
				int random = number(0,m_important_item.size()-1);
				m_send_items.emplace_back(m_important_item[random].first, m_important_item[random].second);
			}

			while (true)
			{
				for (auto it = m_normal_item.begin(); it != m_normal_item.end(); ++it)
				{
					int randomEx = number(0,4);
					if (randomEx == 4)
					{
						int random = number(0,100);
						if (it->second >= random)
						{
							auto itFind = std::find(m_send_items.begin(), m_send_items.end(), it->first);
							if (itFind == m_send_items.end())
							{
								m_send_items.emplace_back(it->first.first, it->first.second);
								if (m_send_items.size() >= 10)
									break;
							}
						}
					}
				}
				if (m_send_items.size() >= 10)
					break;
			}

			std::string cmd_wheel = "";
			if (m_send_items.size())
			{
				for (auto it = m_send_items.begin(); it != m_send_items.end(); ++it)
				{
					cmd_wheel += std::to_string(it->first);
					cmd_wheel += "|";
					cmd_wheel += std::to_string(it->second);
					cmd_wheel += "#";
				}
			}

			int luckyWheel = number(0, 9);
			if (luckyWheel == 0)
				if (number(0, 1) == 0)
					luckyWheel = number(0, 9);

			ch->SetProtectTime("WheelLuckyIndex", luckyWheel);
			ch->SetProtectTime("WheelLuckyItemVnum", m_send_items[luckyWheel].first);
			ch->SetProtectTime("WheelLuckyItemCount", m_send_items[luckyWheel].second);

			ch->SetProtectTime("WheelWorking", 1);

			ch->ChatPacket(CHAT_TYPE_COMMAND, "SetWheelItemData %s", cmd_wheel.c_str());
			ch->ChatPacket(CHAT_TYPE_COMMAND, "OnSetWhell %d", luckyWheel);
		}
		else if (vecArgs[2] == "done")
		{
			if (ch->GetProtectTime("WheelWorking") == 0)
				return;

			ch->AutoGiveItem(ch->GetProtectTime("WheelLuckyItemVnum"), ch->GetProtectTime("WheelLuckyItemCount"));
			ch->ChatPacket(CHAT_TYPE_COMMAND, "GetWheelGiftData %d %d", ch->GetProtectTime("WheelLuckyItemVnum"), ch->GetProtectTime("WheelLuckyItemCount"));
			ch->SetProtectTime("WheelLuckyIndex", 0);
			ch->SetProtectTime("WheelLuckyItemVnum", 0);
			ch->SetProtectTime("WheelLuckyItemCount", 0);
			ch->SetProtectTime("WheelWorking", 0);
		}

	}
}
#endif

