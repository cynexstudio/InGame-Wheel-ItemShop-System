# search

			if (NULL == pkItem->GetProto())
			{
				sys_err("pkItem->GetProto() == NULL (id : %d)", pkItem->GetID());
				return;
			}

			if (100 == pkItem->GetProto()->bAlterToMagicItemPct && 0 == pkItem->GetAttributeCount())
			{
				pkItem->AlterToMagicItem();
			}

# change

#ifdef ENABLE_ITEMSHOP
			DWORD itemVnum = pkItem->GetVnum();
			DWORD itemCount = pkItem->GetCount();
			pkItem->RemoveFromCharacter();
			ITEM_MANAGER::instance().FlushDelayedSave(pkItem);
			LPITEM item = ITEM_MANAGER::Instance().CreateItem(itemVnum, itemCount);
			if(item == NULL)
				return;
			pkItem = item;
#else
			if (NULL == pkItem->GetProto())
			{
				sys_err("pkItem->GetProto() == NULL (id : %d)", pkItem->GetID());
				return;
			}

			if (100 == pkItem->GetProto()->bAlterToMagicItemPct && 0 == pkItem->GetAttributeCount())
			{
				pkItem->AlterToMagicItem();
			}
#endif
