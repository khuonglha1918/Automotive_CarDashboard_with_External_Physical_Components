#ifndef PLAYLISTMODEL_H
#define PLAYLISTMODEL_H

#include <QObject>

class playlistModel : public QObject
{
    Q_OBJECT
public:
    explicit playlistModel(QObject *parent = nullptr);
    void addTrack(const QString &filePath);
    void removeTrack(int index);
    void clearPlaylist();
    QString trackAt(int index) const;
    QStringList tracks() const;
    int count() const;
private:
    QStringList trackList; // List of file paths for tracks in the playlist
    int currentTrackIndex;  // Index of the currently playing track

};

#endif // PLAYLISTMODEL_H
