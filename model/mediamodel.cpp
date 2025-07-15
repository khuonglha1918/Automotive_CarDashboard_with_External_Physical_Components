#include "mediamodel.h"
#include <QDir>
#include <QFileInfo>
#include <QDebug>
#include <QMediaMetaData>
#include <QImage>

MediaModel::MediaModel(QObject *parent)
    : QObject{parent}
{
    player = new QMediaPlayer(this);
    playlist = new playlistModel(this);
    this->loadMusicfromPath();
    connect(this, &MediaModel::musicLoaded, this, &MediaModel::loadtoPlayer);
}

void MediaModel::loadMusicfromPath()
{
    // Load music files from the specified path
    QDir musicDir(musicPath);
    if (!musicDir.exists()) {
        qWarning() << "Music directory does not exist:" << musicPath;
        return;
    }

    QStringList filters;
    filters << "*.mp3" << "*.wav" << "*.flac"; // Add more formats as needed
    musicDir.setNameFilters(filters);

    QStringList musicFiles = musicDir.entryList(QDir::Files);
    for (const QString &file : musicFiles) {
        playlist->addTrack(musicDir.filePath(file));
    }
    emit musicLoaded(); // Emit signal after loading tracks
    qDebug() << "Loaded" << playlist->count() << "tracks from" << musicPath;
}

QString MediaModel::currentTitle() const
{
    return player->metaData().value(QMediaMetaData::Title).toString();
}

QString MediaModel::currentArtist() const
{
    return player->metaData().value(QMediaMetaData::ContributingArtist).toString();
}

QImage MediaModel::currentAlbumArt() const
{

    return player->metaData().value(QMediaMetaData::ThumbnailImage).value<QImage>();
}

int MediaModel::currentIndex() const
{

}

int MediaModel::duration() const
{

}

int MediaModel::position() const
{

}

bool MediaModel::isPlaying() const
{

}

QUrl MediaModel::albumArt() const
{

}

int MediaModel::playlistCount() const
{

}

void MediaModel::play()
{
    if (playlist->count() > 0) {
        player->play();
        qDebug() << "Playing track:" << currentTitle();
    } else {
        qWarning() << "No tracks available to play.";
    }
}

void MediaModel::pause()
{


}

void MediaModel::stop()
{

}

void MediaModel::next()
{

}

void MediaModel::previous()
{

}

void MediaModel::loadtoPlayer()
{
    if (playlist->count() > 0) {
        player->setSource(QUrl::fromLocalFile(playlist->trackAt(0))); // Load the first track for now
    } else {
        qWarning() << "No tracks available in the playlist.";
    }
}

