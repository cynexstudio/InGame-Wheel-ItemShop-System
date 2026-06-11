# Search

	self.RegisterWindow(layer)

# Add after

	if app.ENABLE_ITEMSHOP:
		self.exPos = (0,0)
		self.eventDict={}
		self.eventArgs={}


# Search

	def SetPosition(self, x, y):

# Change

	if app.ENABLE_ITEMSHOP:
		def SetPosition(self, x, y, flag = False):
			if flag == True:
				self.exPos = (x,y)
			wndMgr.SetWindowPosition(self.hWnd, x, y)
	else:
		def SetPosition(self, x, y):
			wndMgr.SetWindowPosition(self.hWnd, x, y)

# Add in window class if not have!

	def SAFE_SetStringEvent(self, event, func, *args):
		self.eventDict[event] =__mem_func__(func)
		self.eventArgs[event] = args

	def SetMouseOverInEvent(self, func, *args):
		self.eventDict["MOUSE_OVER_IN"] = func
		self.eventArgs["MOUSE_OVER_IN"] = args

	def SetMouseOverOutEvent(self, func, *args):
		self.eventDict["MOUSE_OVER_OUT"] = func
		self.eventArgs["MOUSE_OVER_OUT"] = args

	def OnMouseOverIn(self):
		try:
			if self.eventDict["MOUSE_OVER_IN"]:
				if self.eventArgs:
					apply(self.eventDict["MOUSE_OVER_IN"], self.eventArgs["MOUSE_OVER_IN"])
				else:
					self.eventDict["MOUSE_OVER_IN"]()
		except KeyError:
			pass

	def OnMouseOverOut(self):
		try:
			if self.eventDict["MOUSE_OVER_OUT"]:
				if self.eventArgs:
					apply(self.eventDict["MOUSE_OVER_OUT"], self.eventArgs["MOUSE_OVER_OUT"])
				else:
					self.eventDict["MOUSE_OVER_OUT"]()
		except KeyError:
			pass

# Add in class ImageBox

	def SetAlpha(self, alpha):
		wndMgr.SetDiffuseColor(self.hWnd, 1.0, 1.0, 1.0, alpha)
	
	def SetDiffuseColor(self, r, g, b, a):
		wndMgr.SetDiffuseColor(self.hWnd, r, g, b, a)

# Add

def calculateRect(curValue, maxValue):
	try:
		return -1.0 + float(curValue) / float(maxValue)
	except:
		return 0.0
