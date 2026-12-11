/**********************************************************************

Audacity: A Digital Audio Editor

@file WavacityFileConfig.h
@brief Extend FileConfig with application-specific behavior

Paul Licameli split from Prefs.h

**********************************************************************/

#ifndef __WAVACITY_FILE_CONFIG__
#define __WAVACITY_FILE_CONFIG__

#include <memory>
#include <wx/fileconf.h>

/// \brief Our own specialisation of FileConfig.
class WAVACITY_DLL_API WavacityFileConfig final : public wxFileConfig
{
public:
   //! Require a call to this factory, to guarantee proper two-phase initialization
   static std::unique_ptr<WavacityFileConfig> Create(
      const wxString& appName = {},
      const wxString& vendorName = {},
      const wxString& localFilename = {},
      const wxString& globalFilename = {},
      long style = wxCONFIG_USE_LOCAL_FILE | wxCONFIG_USE_GLOBAL_FILE,
      const wxMBConv& conv = wxConvAuto()
   );

   bool Flush(bool bCurrentOnly) override;

   ~WavacityFileConfig() override;

   bool RenameEntry(const wxString& oldName, const wxString& newName) override;
   bool RenameGroup(const wxString& oldName, const wxString& newName) override;
   bool DeleteEntry(const wxString& key, bool bDeleteGroupIfEmpty) override;
   bool DeleteGroup(const wxString& key) override;
   bool DeleteAll() override;

protected:
   bool DoWriteString(const wxString& key, const wxString& szValue) override;
   bool DoWriteLong(const wxString& key, long lValue) override;
#if wxUSE_BASE64
   bool DoWriteBinary(const wxString& key, const wxMemoryBuffer& buf) override;
#endif

private:
   //! Disallow direct constructor call, because a two-phase initialization is required
   WavacityFileConfig(
      const wxString& appName,
      const wxString& vendorName,
      const wxString& localFilename,
      const wxString& globalFilename,
      long style,
      const wxMBConv& conv
   );

   void Init();
   void Warn() const;

   //wxFileConfig already has m_isDirty flag, but it's inaccessible
   bool mDirty{false};
   const wxString mLocalFilename;
};
#endif
