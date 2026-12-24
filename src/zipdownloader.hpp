#pragma once
#include <zipdownloader_export.h>
#include <QString>
#include <QUrl>
#include <QByteArray>
#include <functional>
#include <utility>
#include <vector>

namespace zdl
{
// Argument is the list of extracted files
using success_callback = std::function<void(std::vector<QString>)>;
using progress_callback = std::function<void(qint64, qint64)>;
//! Argument is what went wrong, in the words of the network stack: without it
//! a failed download is indistinguishable from any other, which is exactly the
//! position a user hitting one is in.
//! Empty when the download was cancelled.
using error_callback = std::function<void(const QString&)>;
//! Does nothing once the download is over.
using cancel_function = std::function<void()>;

//! Downloads the archive at @p url and extracts it under @p destination. The
//! callbacks run in the calling thread, from its event loop; the extraction runs
//! in another one, except with WebAssembly. Exactly one of @p success_cb and
//! @p error_cb is called, unless the application quits before.
//!
//! The function returned, to be called in the same thread, stops all this:
//! @p error_cb is called later, once nothing is written any more. The files
//! extracted until then are left in place, as for any other error.
//!
//! Two downloads at once must not have the same @p destination: each one is
//! extracted in a thread of its own, and they would write the same files.
ZIPDOWNLOADER_EXPORT
cancel_function download_and_extract(
    const QUrl& url,
    const QString& destination,
    const success_callback& success_cb,
    const progress_callback& progress_cb,
    const error_callback& error_cb);

ZIPDOWNLOADER_EXPORT
std::vector<std::pair<QString, QByteArray>> unzip_all_files_to_memory(const QByteArray& zipFile);

//! Extract every file of the archive under @p destination, at the paths the
//! archive stores. Returns the files and links written.
//!
//! What a Unix archive records is restored: permissions (the owner always keeps
//! read and write), and symbolic links, created once every file is in place.
//! Where links cannot be created, as on Windows without the privilege, each one
//! becomes a copy of the file it points to.
//!
//! An archive holding an entry which would land outside @p destination, or a
//! link pointing outside it, is refused whole: nothing is written and @p error
//! says which entry it was. One whose files cannot all be written (a full disk)
//! fails too: an empty result and @p error, with what was written left in place.
ZIPDOWNLOADER_EXPORT
std::vector<QString> unzip_all_files_to_folder(
    const QByteArray& zipFile, const QString& destination, QString& error);

//! Same, reading the archive from the file @p zipFile instead of memory.
ZIPDOWNLOADER_EXPORT
std::vector<QString> unzip_all_files_to_folder(
    const QString& zipFile, const QString& destination, QString& error);
}
