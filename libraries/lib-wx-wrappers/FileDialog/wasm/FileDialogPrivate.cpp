#include "Internat.h"
#include "BasicUI.h"
#include "../FileDialog.h"

#include "emscripten.h"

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
    : FileDialogBase(),
      m_filterIndex(0),
      m_callback(nullptr)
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
/*
    parent = GetParentForModalDialog(parent, style);

    if (!FileDialogBase::Create(parent, message, defaultDir, defaultFileName,
                                  wildCard, style, pos, sz, name))
    {
        return false;
    }
*/
    SetWildcard(wildCard);
    SetWindowStyle(style);

    return true;
}

FileDialog::~FileDialog()
{
}

int FileDialog::ShowModal()
{
   return 0;
}

void FileDialog::ShowModal(std::function<void (int)> callback)
{
   m_paths.clear();
   m_callback = callback;

   bool multiple = HasFdFlag(wxFD_MULTIPLE);
   // TODO(ahilss): pass accept file types

   EM_ASM({
      showFileDialog($0, $1);
   }, multiple, this);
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
    return FileDialogBase::GetPath();
}

void FileDialog::GetFilenames(wxArrayString& files) const
{
    GetPaths(files);
}

void FileDialog::GetPaths(wxArrayString& paths) const
{
    paths = m_paths;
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
}

void FileDialog::SetFilename(const wxString& name)
{
    FileDialogBase::SetFilename(name);
}

wxString FileDialog::GetFilename() const
{
    return FileDialogBase::GetFilename();
}

void FileDialog::SetWildcard(const wxString& wildCard)
{
    FileDialogBase::SetWildcard(wildCard);
}

void FileDialog::SetFilterIndex(int filterIndex)
{
    m_filterIndex = filterIndex;
}

int FileDialog::GetFilterIndex() const
{
    return m_filterIndex;
}

void FileDialog::OnOpenFile(const wxString& fileName)
{
   if (m_paths.empty())
      m_path = fileName;

   m_paths.push_back(fileName);
}

void FileDialog::OnSelectionComplete()
{
   // The callback can delete this dialog.
   auto callback = std::move(m_callback);

   if (callback)
      callback(m_paths.empty() ? wxID_CANCEL : wxID_OK);
}

void FileDialog::OnOpenFileFailed(const wxString& fileName)
{
    BasicUI::ShowMessageBox(
        XO("Could not open file: %s").Format(fileName),
        BasicUI::MessageBoxOptions{}.Caption(XO("Error Opening File")).Centered());
}

extern "C" {

void EMSCRIPTEN_KEEPALIVE OpenFileCallback(
   FileDialog *dialog,
   const char *fileName,
   int retCode)
{
   if (!fileName)
      dialog->OnSelectionComplete();
   else if (retCode == 0)
      dialog->OnOpenFile(wxString::FromUTF8(fileName));
   else
      dialog->OnOpenFileFailed(wxString::FromUTF8(fileName));
}

}
