#include "Internat.h"
#include "widgets/AudacityMessageBox.h"
#include "../FileDialog.h"

#include <wx/filename.h> // wxFilename
#include <wx/sizer.h>

//-----------------------------------------------------------------------------
// FileDialog
//-----------------------------------------------------------------------------

IMPLEMENT_DYNAMIC_CLASS(FileDialog,FileDialogBase)

BEGIN_EVENT_TABLE(FileDialog,FileDialogBase)
    EVT_SIZE(FileDialog::OnSize)
END_EVENT_TABLE()

FileDialog::FileDialog(wxWindow *parent, const wxString& message,
                           const wxString& defaultDir,
                           const wxString& defaultFileName,
                           const wxString& wildCard,
                           long style, const wxPoint& pos,
                           const wxSize& sz,
                           const wxString& name)
    : FileDialogBase()
{
    Create(parent, message, defaultDir, defaultFileName, wildCard, style, pos, sz, name);
}

bool FileDialog::Create(wxWindow *parent, const wxString& message,
                           const wxString& defaultDir,
                           const wxString& defaultFileName,
                           const wxString& wildCard,
                           long style, const wxPoint& pos,
                           const wxSize& sz,
                           const wxString& name)
{
    parent = GetParentForModalDialog(parent, style);

    if (!FileDialogBase::Create(parent, message, defaultDir, defaultFileName,
                                  wildCard, style, pos, sz, name))
    {
        return false;
    }

    return true;
}

FileDialog::~FileDialog()
{
}

int FileDialog::ShowModal()
{
    return wxDialog::ShowModal();
}

void FileDialog::ShowModal(std::function<void (int)> callback) {
    wxDialog::ShowModal(callback);
}

// Change the currently displayed extension
void FileDialog::SetFileExtension(const wxString& extension)
{
}

void FileDialog::DoSetSize(int WXUNUSED(x), int WXUNUSED(y),
                             int WXUNUSED(width), int WXUNUSED(height),
                             int WXUNUSED(sizeFlags))
{
}

void FileDialog::OnSize(wxSizeEvent&)
{
}

wxString FileDialog::GetPath() const
{
    return m_fc.GetPath();
}

void FileDialog::GetFilenames(wxArrayString& files) const
{
    m_fc.GetFilenames( files );
}

void FileDialog::GetPaths(wxArrayString& paths) const
{
    m_fc.GetPaths( paths );
}

void FileDialog::SetMessage(const wxString& message)
{
    m_message = message;
    SetTitle(message);
}

void FileDialog::SetPath(const wxString& path)
{
    FileDialogBase::SetPath(path);
}

void FileDialog::SetDirectory(const wxString& dir)
{
    FileDialogBase::SetDirectory(dir);

    m_fc.SetDirectory(dir);
}

void FileDialog::SetFilename(const wxString& name)
{
    FileDialogBase::SetFilename(name);
}

wxString FileDialog::GetFilename() const
{
    wxString currentFilename( m_fc.GetFilename() );
    if (currentFilename.empty())
    {
        // m_fc.GetFilename() will return empty until the dialog has been shown
        // in which case use any previously provided value
        currentFilename = m_fileName;
    }
    return currentFilename;
}

void FileDialog::SetWildcard(const wxString& wildCard)
{
    FileDialogBase::SetWildcard(wildCard);
    m_fc.SetWildcard( GetWildcard() );
}

void FileDialog::SetFilterIndex(int filterIndex)
{
    m_fc.SetFilterIndex( filterIndex );
}

int FileDialog::GetFilterIndex() const
{
    return m_fc.GetFilterIndex();
}
