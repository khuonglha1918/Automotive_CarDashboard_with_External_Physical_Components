#ifndef MEDIAMODEL_H
#define MEDIAMODEL_H

#include <QObject>
#include <QMediaPlayer>
#include "playlistmodel.h"
class MediaModel : public QObject
{
    Q_OBJECT
public:
    explicit MediaModel(QObject *parent = nullptr);
    void loadMusicfromPath();
    QString currentTitle() const;
    QString currentArtist() const;
    QImage currentAlbumArt() const;
    int currentIndex() const;
    int duration() const;           // In milliseconds
    int position() const;          // In milliseconds
    bool isPlaying() const;
    QUrl albumArt() const;
    int playlistCount() const;


    //control functions
    void play();
    void pause();
    void stop();
    void next();
    void previous();

private:
    QMediaPlayer *player; // Media player instance
    QString const musicPath = "../resource/Music";
    playlistModel *playlist;

private slots:
    void loadtoPlayer();

signals:
    void musicLoaded();



};

#endif // MEDIAMODEL_H
