#include "mediamodel.h"
#include <QRandomGenerator>
#include <QUrl>
#include <QFileInfo>

MediaModel::MediaModel(QObject *parent)
    : QObject(parent)
{
    m_songList = {
        "qrc:/resource/Music/LuonYeuDoi-Den-8692742.mp3",
        "qrc:/resource/Music/MuonNganGiacMo-Kha-35861436.mp3",
        "qrc:/resource/Music/przwye8p0e.mp3",
        "qrc:/resource/Music/ThucGiac-DaLAB-7048212.mp3",
        "qrc:/resource/Music/TungNgayYeuEmAcoustic-buitruonglinh-16952808.mp3",
        "qrc:/resource/Music/neulucdo.mp3",
        "qrc:/resource/Music/AnhChangThe-PhamKy-6915970.mp3",
        "qrc:/resource/Music/ANHVUI-PhamKy-11836366.mp3"
    };
}

int MediaModel::songCount() const
{
    return m_songList.size();
}

void MediaModel::next()
{
    if (m_isShuffling)
        m_currentIndex = QRandomGenerator::global()->bounded(m_songList.size());
    else
        m_currentIndex = (m_currentIndex + 1) % m_songList.size();
}

void MediaModel::previous()
{
    m_currentIndex = (m_currentIndex - 1 + m_songList.size()) % m_songList.size();
}

void MediaModel::shuffle()
{
    m_isShuffling = !m_isShuffling;
}

void MediaModel::repeat(QMediaPlayer *player)
{
    m_isRepeating = !m_isRepeating;
    if (player) {
        player->setLoops(m_isRepeating ? QMediaPlayer::Infinite : 1);
    }
}

void MediaModel::loadToPlayer(QMediaPlayer *player)
{
    if (!player || m_songList.isEmpty()) return;

    QUrl songUrl(m_songList[m_currentIndex]);
    player->setSource(songUrl);
}
