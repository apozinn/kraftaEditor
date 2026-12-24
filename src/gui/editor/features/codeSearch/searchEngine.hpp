#pragma once

#include <vector>
#include <wx/stc/stc.h>
#include <wx/weakref.h>

class CodeSearchEngine {
public:
	explicit CodeSearchEngine(wxStyledTextCtrl *editor);
	~CodeSearchEngine();

	void Find(const wxString &query, int flags, bool select = true);
	void Next() { Step(1); }
	void Previous() { Step(-1); }
	void Clear();

	size_t Count() const { return m_matches.size(); }
	size_t Current() const { return m_current + 1; } 

private:
	struct Match {
		int start;
		int end;
	};

	static constexpr int INDICATOR_ALL = 20;
	static constexpr int INDICATOR_CURRENT = 21;

	void SetupIndicator(int indicator, const wxColour &colour, int alpha);
	void Paint(int indicator, const Match &match);
	void PaintCurrent(bool select);
	void Step(int direction);

	wxWeakRef<wxStyledTextCtrl> m_editor;
	std::vector<Match> m_matches;
	int m_current = -1;
};
