# search

		def ItemShopSetDragonCoin(self,dragonCoin):

# add after

		def ItemShopUpdateItem(self, itemID, itemMaxSellingCount):
			self.MakeItemShopWindow()
			self.wndItemShop.UpdateItem(itemID, itemMaxSellingCount)
