# Search

PyObject* wndImageSetDiffuseColor(PyObject* poSelf, PyObject* poArgs)

# Change

PyObject* wndImageSetDiffuseColor(PyObject* poSelf, PyObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!PyTuple_GetWindow(poArgs, 0, &pWindow))
		return Py_BuildException();
	float fr;
	if (!PyTuple_GetFloat(poArgs, 1, &fr))
		return Py_BuildException();
	float fg;
	if (!PyTuple_GetFloat(poArgs, 2, &fg))
		return Py_BuildException();
	float fb;
	if (!PyTuple_GetFloat(poArgs, 3, &fb))
		return Py_BuildException();
	float fa;
	if (!PyTuple_GetFloat(poArgs, 4, &fa))
		return Py_BuildException();
	if (pWindow->IsType(UI::CImageBox::Type()))
		((UI::CImageBox*)pWindow)->SetDiffuseColor(fr, fg, fb, fa);
	else if (pWindow->IsType(UI::CExpandedImageBox::Type()))
		((UI::CExpandedImageBox*)pWindow)->SetDiffuseColor(fr, fg, fb, fa);
	return Py_BuildNone();
}

