#ifndef MEDIAMODEL_H
#define MEDIAMODEL_H

#include <QObject>
#include <QVector>
#include <QString>
#include <QMediaPlayer>
#include <QStringList>

class MediaModel : public QObject
{
    Q_OBJECT

public:
    explicit MediaModel(QObject *parent = nullptr);

    int songCount() const;
    QString currentSong() const;
    void next();
    void previous();
    void shuffle();
    void repeat(QMediaPlayer *player);
    void loadToPlayer(QMediaPlayer *player);

private:
    QStringList  m_songList;
    int m_currentIndex = 0;
    bool m_isShuffling = false;
    bool m_isRepeating = false;
};

#endif // MEDIAMODEL_H
