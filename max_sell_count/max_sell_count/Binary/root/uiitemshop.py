# Search

LIST_ITEM_SELLING_COUNT=7

# Add after

LIST_ITEM_MAX_SELLING_COUNT=8


# Search

		if itemData[LIST_ITEM_TOP_SELLING_INDEX] >= 0 and itemData[LIST_ITEM_TOP_SELLING_INDEX] <= 10:
			self.SetItemType(1)
		elif itemData[LIST_ITEM_TIME] > 0 or itemData[LIST_ITEM_DISCOUNT] > 0:
			self.SetItemType(3)
		elif itemData[LIST_ITEM_ADDED_TIME] > app.GetGlobalTimeStamp()-(60*60*24*3):
			self.SetItemType(2)

# Add after

		self.SetLastSellCount(itemData[LIST_ITEM_MAX_SELLING_COUNT])


# Search

def ItemShopAppendItem(categoryIndex, categorySubIndex, itemID, itemVnum, itemPrice, itemDiscount, itemOffertime, itemTopSelling, itemAddedTime, itemSellingCount):

# change

def ItemShopAppendItem(categoryIndex, categorySubIndex, itemID, itemVnum, itemPrice, itemDiscount, itemOffertime, itemTopSelling, itemAddedTime, itemSellingCount, itemMaxSellingCount):
	if not itemshopData.has_key(categoryIndex):
		subCategoryList=[]
		for x in xrange(10):
			subCategoryList.append([])
		itemshopData[categoryIndex] = subCategoryList
	itemshopData[categoryIndex][categorySubIndex].append([itemID, itemVnum, itemPrice, itemDiscount, itemOffertime, itemTopSelling, itemAddedTime, itemSellingCount, itemMaxSellingCount])

def ItemShopUpdateItem(itemID, itemVnum, itemPrice, itemDiscount, itemOffertime, itemTopSelling, itemAddedTime, itemSellingCount, itemMaxSellingCount):
	global itemshopData
	for key, items in itemshopData.items():
		for subCategory in items:
			for shopItem in subCategory:
				if shopItem[0] == itemID:
					shopItem = [itemID, itemVnum, itemPrice, itemDiscount, itemOffertime, itemTopSelling, itemAddedTime, itemSellingCount, itemMaxSellingCount]
					return

# search

	def SetDragonCoinReal(self, dragonCoinValue):

# add before

	def UpdateItem(self, itemID, itemMaxSellingCount):
		itemList = self.children["itemListBox"].GetItems()
		for listBox in itemList:
			for shopItem in listBox.children:
				if isinstance(shopItem, ItemShopItem):
					if shopItem.data[LIST_ITEM_ID] == itemID:
						shopItem.data[LIST_ITEM_MAX_SELLING_COUNT] = itemMaxSellingCount
						shopItem.LoadData(shopItem.data)

# search

		self.SetBuyButton(itemData[LIST_ITEM_TIME])

# change


		self.SetBuyButton(itemData[LIST_ITEM_TIME], itemData[LIST_ITEM_MAX_SELLING_COUNT])

# search

	def ClearChildren(self, childrenName):

# add before

	def SetLastSellCount(self, maxSellingCount):

		if maxSellingCount != -1:
			self.ClearChildren("maxSelling")

			maxSelling = MultiTextLine()
			maxSelling.SetParent(self)
			maxSelling.SetTextRange(20)
			maxSelling.SetTextType("horizontal#right")
			maxSelling.SetFontName("Tahoma:12")
			maxSelling.SetText("Last Count: %d"%maxSellingCount)
			maxSelling.SetPosition(self.GetWidth()-5, 4)
			maxSelling.Show()
			self.childrenTextLine["maxSelling"] = maxSelling

# Search


	def SetBuyButton(self, time):

# change

	def SetBuyButton(self, time, maxSellingCount = -1):

# Search

		if time != 0 and app.GetGlobalTimeStamp() > time:

# change

		if((time != 0 and app.GetGlobalTimeStamp() > time) or maxSellingCount == 0):

