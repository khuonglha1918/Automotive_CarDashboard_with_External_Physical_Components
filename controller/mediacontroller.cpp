#include "mediacontroller.h"
#include <QDebug>
#include <QAudioOutput>
#include <QMediaPlayer>
#include <QMediaMetaData>
#include <QStringList>
#include <QVariant>
#include <QImage>
#include <QBuffer>
#include <QByteArray>

MediaController::MediaController(QObject *parent)
    : QObject(parent)
{
    connect(&m_player, &QMediaPlayer::mediaStatusChanged,
            this, &MediaController::handleMediaStatusChanged);
    connect(&m_player, &QMediaPlayer::playbackStateChanged,
            this, &MediaController::onPlayerStateChanged);
    connect(&m_player, &QMediaPlayer::positionChanged, this, &MediaController::positionChanged);
    connect(&m_player, &QMediaPlayer::durationChanged, this, &MediaController::durationChanged);
    connect(&m_player, &QMediaPlayer::metaDataChanged, this, [this]() {
        emit currentArtistChanged();
        emit currentSongChanged();
        emit albumArtChanged();
    });

    QAudioOutput *audioOutput = new QAudioOutput(this);
    m_player.setAudioOutput(audioOutput);
    audioOutput->setVolume(1.0);
    m_model.loadToPlayer(&m_player);
}

void MediaController::play()
{
    m_player.play();
    emit playingChanged();
}

void MediaController::pause()
{
    m_player.pause();
    emit playingChanged();
}

void MediaController::toggle()
{
    if (m_player.playbackState() == QMediaPlayer::PlayingState) {
        pause();
    } else {
        play();
    }
}

void MediaController::next()
{
    m_model.next();
    m_model.loadToPlayer(&m_player);
    play();
    emit currentSongChanged();
}

void MediaController::previous()
{
    m_model.previous();
    m_model.loadToPlayer(&m_player);
    play();
    emit currentSongChanged();
}

void MediaController::shuffle()
{
    m_model.shuffle();
}

void MediaController::repeat(bool repeat)
{
    m_isRepeating = repeat;

}

void MediaController::onPlayerStateChanged(QMediaPlayer::PlaybackState state)
{
    bool nowPlaying = (state == QMediaPlayer::PlayingState);
    if (m_isPlaying != nowPlaying) {
        m_isPlaying = nowPlaying;
        emit isPlayingChanged(m_isPlaying);
    }
}

QString MediaController::currentSongName() const
{
    QVariant titleData = m_player.metaData().value(QMediaMetaData::Title);

    if (titleData.isValid() && titleData.canConvert<QString>()) {
        return titleData.toString();
    }

    return "Unknown Title";
}

QString MediaController::currentArtist() const
{
    QVariant artistData = m_player.metaData().value(QMediaMetaData::ContributingArtist);

    if (artistData.isValid() && artistData.canConvert<QStringList>()) {
        QStringList artists = artistData.toStringList();
        if (!artists.isEmpty())
            return artists.first();
    }

    return "Unknown Artist";
}

QString MediaController::albumArt() const
{
    QVariant artData = m_player.metaData().value(QMediaMetaData::ThumbnailImage);
    if (artData.isValid() && artData.canConvert<QImage>()) {
        QImage img = artData.value<QImage>();
        if (!img.isNull()) {
            QByteArray ba;
            QBuffer buffer(&ba);
            buffer.open(QIODevice::WriteOnly);
            img.save(&buffer, "PNG");

            return QStringLiteral("data:image/png;base64,%1")
                .arg(QString::fromLatin1(ba.toBase64()));
        }
    }
    return QStringLiteral("qrc:/resource/default_album.png");
}

void MediaController::handleMediaStatusChanged(QMediaPlayer::MediaStatus status)
{
    if (status == QMediaPlayer::EndOfMedia) {
        if (m_isRepeating) {
            m_player.setPosition(0);
            m_player.play();
        } else {
            next();
            m_player.play();
        }
    }
}

qint64 MediaController::position() const {
    return m_player.position();
}

void MediaController::setPosition(qint64 pos) {
    m_player.setPosition(pos);
}

qint64 MediaController::duration() const {
    return m_player.duration();
}
