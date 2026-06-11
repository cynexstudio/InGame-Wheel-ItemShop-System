# Search

	void				ClearStone();

# add after

#ifdef ENABLE_ITEMSHOP
	long long			GetDragonCoin();
	void				SetDragonCoin(long long amount);
	void				SetProtectTime(const std::string& flagname, int value);
	int					GetProtectTime(const std::string& flagname) const;
	std::map<std::string, int>  m_protection_Time;
#endif

