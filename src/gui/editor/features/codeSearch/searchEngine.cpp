#include "searchEngine.hpp"

#include <algorithm>

CodeSearchEngine::CodeSearchEngine(wxStyledTextCtrl *editor) : m_editor(editor) {
	SetupIndicator(INDICATOR_ALL, wxColour(255, 200, 40), 70);
	SetupIndicator(INDICATOR_CURRENT, wxColour(255, 130, 0), 130);
}

CodeSearchEngine::~CodeSearchEngine() { Clear(); }

void CodeSearchEngine::SetupIndicator(int indicator, const wxColour &colour,
								  int alpha) {
	if (!m_editor)
		return;

	m_editor->IndicatorSetStyle(indicator, wxSTC_INDIC_ROUNDBOX);
	m_editor->IndicatorSetForeground(indicator, colour);
	m_editor->IndicatorSetAlpha(indicator, alpha);
	m_editor->IndicatorSetOutlineAlpha(indicator, 255);
}

void CodeSearchEngine::Clear() {
	m_matches.clear();
	m_current = -1;

	if (!m_editor)
		return;

	for (int indicator : {INDICATOR_ALL, INDICATOR_CURRENT}) {
		m_editor->SetIndicatorCurrent(indicator);
		m_editor->IndicatorClearRange(0, m_editor->GetLength());
	}
}

void CodeSearchEngine::Find(const wxString &query, int flags, bool select) {
	Clear();

	if (!m_editor || query.empty())
		return;

	const int length = m_editor->GetLength();
	m_editor->SetSearchFlags(flags);

	for (int from = 0; from < length;) {
		m_editor->SetTargetRange(from, length);
		const int start = m_editor->SearchInTarget(query);
		if (start < 0) 
			break;

		const int end = m_editor->GetTargetEnd();
		if (end > start) {
			m_matches.push_back({start, end});
			from = end;
		} else {
			from = m_editor->PositionAfter(end); 
		}
	}

	if (m_matches.empty())
		return;

	for (const Match &match : m_matches)
		Paint(INDICATOR_ALL, match);

	const int cursor = m_editor->GetSelectionStart();
	const auto it = std::lower_bound(
		m_matches.begin(), m_matches.end(), cursor,
		[](const Match &match, int pos) { return match.start < pos; });

	m_current = it == m_matches.end() ? 0 : it - m_matches.begin();
	PaintCurrent(select);
}

void CodeSearchEngine::Step(int direction) {
	if (!m_editor || m_matches.empty())
		return;

	const int count = static_cast<int>(m_matches.size());
	m_current = (m_current + direction + count) % count;
	PaintCurrent(true);
}

void CodeSearchEngine::Paint(int indicator, const Match &match) {
	m_editor->SetIndicatorCurrent(indicator);
	m_editor->IndicatorFillRange(match.start, match.end - match.start);
}

void CodeSearchEngine::PaintCurrent(bool select) {
	m_editor->SetIndicatorCurrent(INDICATOR_CURRENT);
	m_editor->IndicatorClearRange(0, m_editor->GetLength());

	const Match &match = m_matches[m_current];
	Paint(INDICATOR_CURRENT, match);

	if (!select)
		return;

	m_editor->EnsureVisibleEnforcePolicy(
		m_editor->LineFromPosition(match.start));
	m_editor->SetSelection(match.start, match.end);
	m_editor->ScrollRange(match.end, match.start);
}
