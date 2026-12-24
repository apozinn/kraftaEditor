#include "codeSearch.hpp"
#include "ui/ids.hpp"

Search::Search(wxWindow *parent, const wxString &defaultLabel,
			   wxStyledTextCtrl *editor)
	: wxPanel(parent, +GUI::ControlID::CodeSearch), m_editor(editor),
	  m_engine(editor) {
	SetBackgroundColour(parent->GetBackgroundColour());
	SetForegroundColour(parent->GetForegroundColour());

	m_input = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition,
							 FromDIP(wxSize(200, -1)), wxBORDER_NONE);
	m_input->SetHint(_("Search"));
	m_input->SetBackgroundColour(GetBackgroundColour());
	m_input->SetForegroundColour(GetForegroundColour());

	m_counter = new wxStaticText(
		this, wxID_ANY, wxEmptyString, wxDefaultPosition,
		FromDIP(wxSize(60, -1)), wxALIGN_RIGHT | wxST_NO_AUTORESIZE);

	auto *sizer = new wxBoxSizer(wxHORIZONTAL);
	const auto flags = wxSizerFlags().CenterVertical().Border(wxALL, FromDIP(4));

	sizer->Add(m_input, flags);
	sizer->Add(m_counter, flags);
	CreateToggle(sizer, "Aa", _("Match case"), wxSTC_FIND_MATCHCASE);
	CreateToggle(sizer, "W", _("Whole word"), wxSTC_FIND_WHOLEWORD);
	CreateToggle(sizer, ".*", _("Regular expression"),
				 wxSTC_FIND_REGEXP | wxSTC_FIND_CXX11REGEX);
	sizer->Add(CreateButton(wxString::FromUTF8("↑"), _("Previous (Shift+Enter)"),
							[this] { Navigate(false); }),
			   flags);
	sizer->Add(CreateButton(wxString::FromUTF8("↓"), _("Next (Enter)"),
							[this] { Navigate(true); }),
			   flags);
	sizer->Add(CreateButton(wxString::FromUTF8("✕"), _("Close (Esc)"),
							[this] { Close(); }),
			   flags);
	SetSizerAndFit(sizer);

	m_input->Bind(wxEVT_TEXT, [this](wxCommandEvent &) { RunSearch(); });
	Bind(wxEVT_CHAR_HOOK, &Search::OnKey, this);
	Bind(wxEVT_PAINT, &Search::OnPaint, this);
	parent->Bind(wxEVT_SIZE, &Search::OnParentSize, this);
	if (m_editor)
		m_editor->Bind(wxEVT_STC_CHANGE, &Search::OnEditorChange, this);

	Reposition();
	Raise();

	m_input->ChangeValue(defaultLabel);
	RunSearch();
	FocusInput();
}

Search::~Search() {
	GetParent()->Unbind(wxEVT_SIZE, &Search::OnParentSize, this);
	if (m_editor)
		m_editor->Unbind(wxEVT_STC_CHANGE, &Search::OnEditorChange, this);
}

void Search::FocusInput() {
	m_input->SetFocus();
	m_input->SelectAll();
}

wxStaticText *Search::CreateButton(const wxString &label,
								   const wxString &tooltip,
								   std::function<void()> action) {
	auto *button = new wxStaticText(this, wxID_ANY, label, wxDefaultPosition,
									FromDIP(wxSize(24, -1)),
									wxALIGN_CENTRE_HORIZONTAL |
										wxST_NO_AUTORESIZE);
	button->SetToolTip(tooltip);
	button->SetCursor(wxCursor(wxCURSOR_HAND));
	if (action)
		button->Bind(wxEVT_LEFT_DOWN, [action](wxMouseEvent &) { action(); });
	return button;
}

void Search::CreateToggle(wxSizer *sizer, const wxString &label,
						  const wxString &tooltip, int flag) {
	wxStaticText *button = CreateButton(label, tooltip);

	button->Bind(wxEVT_LEFT_DOWN, [this, button, flag](wxMouseEvent &) {
		m_flags ^= flag;
		button->SetForegroundColour((m_flags & flag) ? wxColour(255, 150, 30)
													 : GetForegroundColour());
		button->Refresh();
		RunSearch();
	});
	sizer->Add(button, wxSizerFlags().CenterVertical().Border(wxALL, FromDIP(4)));
}

void Search::RunSearch(bool select) {
	m_engine.Find(m_input->GetValue(), m_flags, select);
	UpdateCounter();
}

void Search::UpdateCounter() {
	const bool notFound = !m_input->IsEmpty() && m_engine.Count() == 0;

	m_counter->SetForegroundColour(notFound ? wxColour(230, 80, 80)
											: GetForegroundColour());
	m_counter->SetLabel(
		m_input->IsEmpty()
			? wxString()
			: wxString::Format("%zu/%zu", m_engine.Current(), m_engine.Count()));
	m_counter->Refresh();
}

void Search::Navigate(bool forward) {
	forward ? m_engine.Next() : m_engine.Previous();
	UpdateCounter();
}

void Search::Close() {
	m_engine.Clear();
	if (m_editor)
		m_editor->SetFocus();

	Hide();
	CallAfter([this] { Destroy(); });
}

void Search::Reposition() {
	const int x = GetParent()->GetClientSize().GetWidth() - GetSize().GetWidth() -
				  FromDIP(110);
	SetPosition(wxPoint(wxMax(x, 0), FromDIP(50)));
}

void Search::OnKey(wxKeyEvent &event) {
	switch (event.GetKeyCode()) {
	case WXK_ESCAPE:
		Close();
		break;
	case WXK_RETURN:
	case WXK_NUMPAD_ENTER:
	case WXK_F3:
		Navigate(!event.ShiftDown());
		break;
	default:
		event.Skip();
	}
}

void Search::OnPaint(wxPaintEvent &) {
	wxPaintDC dc(this);

	dc.SetBrush(*wxTRANSPARENT_BRUSH);
	dc.SetPen(wxPen(GetForegroundColour().ChangeLightness(60)));
	dc.DrawRectangle(GetClientSize());
}

void Search::OnParentSize(wxSizeEvent &event) {
	Reposition();
	event.Skip();
}

void Search::OnEditorChange(wxStyledTextEvent &event) {
	RunSearch(false);
	event.Skip();
}
