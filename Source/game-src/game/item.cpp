# search

	if (m_pkRealTimeExpireEvent)
		return;

# add after

#ifdef ENABLE_ITEMSHOP
	if (GetWindow() == RESERVED_WINDOW)
		return;
#endif
