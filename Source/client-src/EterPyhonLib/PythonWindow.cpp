# Search

	CExpandedImageBox::~CExpandedImageBox()
	{
		OnDestroyInstance();
	}

# Add after

	void CExpandedImageBox::SetDiffuseColor(float fr, float fg, float fb, float fa)
	{
		if (!m_pImageInstance)
			return;
		((CGraphicExpandedImageInstance*)m_pImageInstance)->SetDiffuseColor(fr, fg, fb, fa);
	}