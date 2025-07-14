#include "mediamodel.h"

MediaModel::MediaModel(QObject *parent)
    : QObject{parent}
{}

void playlistModel::addTrack(const QString &filePath)
{
    if (!filePath.isEmpty()) {
        trackList.append(filePath);
        if (currentTrackIndex < 0) {
            currentTrackIndex = 0; // Set to first track if no track is currently playing
        }
    }
    else {
        qWarning() << "Attempted to add an empty file path to the playlist.";
    }

}

void playlistModel::removeTrack(int index)
{
    if (index >= 0 && index < trackList.size()) {
        trackList.removeAt(index);
        if (currentTrackIndex >= trackList.size()) {
            currentTrackIndex = trackList.size() - 1; // Adjust current index if it exceeds the new size
        }
    } else {
        qWarning() << "Attempted to remove a track at an invalid index:" << index;
    }

}

void playlistModel::clearPlaylist()
{
    trackList.clear();
    currentTrackIndex = -1; // Reset current track index
    qDebug() << "Playlist cleared.";

}

QString playlistModel::trackAt(int index) const
{
    if (index >= 0 && index < trackList.size()) {
        return trackList.at(index);
    } else {
        qWarning() << "Attempted to access a track at an invalid index:" << index;
        return QString();
    }

}

qstringList playlistModel::tracks() const
{
    return trackList;

}

int playlistModel::count() const
{
    return trackList.size();
}
