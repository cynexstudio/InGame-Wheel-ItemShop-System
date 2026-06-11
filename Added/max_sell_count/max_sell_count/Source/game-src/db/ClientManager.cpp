# Search

			str_to_number(ishopData.month_limit, row[col++]);

# Add after

			str_to_number(ishopData.maxSellCount, row[col++]);

# Search

								const TIShopData& itemData = *itReal;

# Change

								TIShopData& itemData = *itReal;

# Search


									if (itemPrice > accountDragonCoin)

# add before

									bool needUpdatePacket = false;
									if (itemData.maxSellCount != -1)
									{
										if(itemData.maxSellCount==0)
										{
											BYTE returnType = 4;
											pkPeer->EncodeHeader(HEADER_DG_ITEMSHOP, dwHandle, sizeof(BYTE) + sizeof(BYTE));
											pkPeer->Encode(&subIndex, sizeof(BYTE));
											pkPeer->Encode(&returnType, sizeof(BYTE));
											return;
										}
										needUpdatePacket = true;
										itemData.maxSellCount-=1;
									}

# Search

									ItemShopIncreaseSellCount(itemID, itemCount);

# Change

									//ItemShopIncreaseSellCount(itemID, itemCount);

# Search

									snprintf(szQuery, sizeof(szQuery), "INSERT INTO player.ishop_log (accountID, playerName, buyDate, buyTime, ipAdress, itemID, itemVnum, itemCount, itemPrice) VALUES(%u, '%s', NOW(), %d, '%s', %d, %u, %d, %lld)", accountID, playerName, time(0), ipAdress, itemID, itemData.itemVnum, itemCount, itemPrice);
									delete CDBManager::instance().DirectQuery(szQuery, SQL_PLAYER);

# Add after

									itemData.sellCount += 1;
									snprintf(szQuery, sizeof(szQuery), "UPDATE player.ishop_data SET sellCount = %lld, maxSellCount = %d WHERE id = %u", itemData.sellCount, itemData.maxSellCount, itemID);
									std::unique_ptr<SQLMsg> pMsgLast(CDBManager::instance().DirectQuery(szQuery));

# Search

									if (isLogOpen)
										pkPeer->Encode(&logData, sizeof(TIShopLogData));

# add after

									if (needUpdatePacket)
									{
										BYTE updatePacket = ITEMSHOP_UPDATE_ITEM;
										TEMP_BUFFER buf;
										buf.write(&updatePacket, sizeof(BYTE));
										buf.write(&itemData, sizeof(itemData));
										pkPeer->EncodeHeader(HEADER_DG_ITEMSHOP, dwHandle, buf.size());
										pkPeer->Encode(buf.read_peek(), buf.size());
									}

