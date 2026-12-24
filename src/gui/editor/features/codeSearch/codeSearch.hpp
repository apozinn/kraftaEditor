#pragma once

#include <functional>
#include <wx/wx.h>

#include "searchEngine.hpp"

class Search : public wxPanel {
public:
	Search(wxWindow *parent, const wxString &defaultLabel,
		   wxStyledTextCtrl *editor);
	~Search() override;

	void FocusInput();

private:
	wxStaticText *CreateButton(const wxString &label, const wxString &tooltip,
							   std::function<void()> action = {});
	void CreateToggle(wxSizer *sizer, const wxString &label,
					  const wxString &tooltip, int flag);

	void RunSearch(bool select = true);
	void UpdateCounter();
	void Navigate(bool forward);
	void Close();
	void Reposition();

	void OnKey(wxKeyEvent &event);
	void OnPaint(wxPaintEvent &event);
	void OnParentSize(wxSizeEvent &event);
	void OnEditorChange(wxStyledTextEvent &event);

	wxWeakRef<wxStyledTextCtrl> m_editor;
	CodeSearchEngine m_engine;
	wxTextCtrl *m_input = nullptr;
	wxStaticText *m_counter = nullptr;
	int m_flags = 0;
};
