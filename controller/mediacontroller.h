#ifndef MEDIACONTROLLER_H
#define MEDIACONTROLLER_H

#include <QObject>
#include <QMediaPlayer>
#include "mediamodel.h"
#include <QUrl>

class MediaController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool isPlaying READ isPlaying NOTIFY isPlayingChanged)
    Q_PROPERTY(QString currentSongName READ currentSongName NOTIFY currentSongChanged)
    Q_PROPERTY(qint64 position READ position WRITE setPosition NOTIFY positionChanged)
    Q_PROPERTY(qint64 duration READ duration NOTIFY durationChanged)
    Q_PROPERTY(QString currentArtist READ currentArtist NOTIFY currentArtistChanged)
    Q_PROPERTY(QString albumArt READ albumArt NOTIFY albumArtChanged)

public:
    explicit MediaController(QObject *parent = nullptr);

    Q_INVOKABLE void play();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void toggle();
    Q_INVOKABLE void next();
    Q_INVOKABLE void previous();
    Q_INVOKABLE void shuffle();
    Q_INVOKABLE void repeat(bool repeat);

    bool isPlaying() const { return m_isPlaying; }
    QString currentSongName() const;
    QString currentArtist() const;

    qint64 position() const;
    void setPosition(qint64 pos);
    qint64 duration() const;
    QString albumArt() const;

signals:
    void playingChanged();
    void currentSongChanged();

    void positionChanged();
    void durationChanged();
    void currentArtistChanged();
    void isPlayingChanged(bool isPlaying);
    void albumArtChanged();

private slots:
    void handleMediaStatusChanged(QMediaPlayer::MediaStatus status);
    void onPlayerStateChanged(QMediaPlayer::PlaybackState state);

private:
    QMediaPlayer m_player;
    MediaModel m_model;
    bool m_isPlaying = false;
    bool m_isRepeating = false;
};

#endif // MEDIACONTROLLER_H
