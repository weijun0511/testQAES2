/**
 *  AES Crypto - Qt 5.15.2 + OpenSSL 1.1.1w
 *
 *  AES-256-CBC 加解密類別
 *
 *  .pro 需要加入：
 *      INCLUDEPATH += $$PWD/openssl-1.1.1w-build-output/include/openssl
 *      LIBS += -L$$PWD/openssl-1.1.1w-build-output/lib \
 *      -lssl \
 *      -lcrypto \
 *      -lws2_32
 */

#ifndef QAESENCRYPTION_H
#define QAESENCRYPTION_H

#include "openssl/evp.h"
#include "openssl/rand.h"
#include <QDebug>
#include <QString>
#include <QByteArray>

class QAESEncryption
{
public:
    // key 建議用 32 bytes（256 bit）
    // iv  建議用 16 bytes（128 bit）
    explicit QAESEncryption(const QByteArray &key, const QByteArray &iv);

    // 加密，回傳 Base64 字串（方便存設定檔）
    QString encrypt(const QString &plainText);

    // 解密，傳入 Base64 字串，回傳原始明文
    QString decrypt(const QString &base64CipherText);

    // 產生隨機 Key（32 bytes）
    static QByteArray generateKey();

    // 產生隨機 IV（16 bytes）
    static QByteArray generateIV();

private:
    QByteArray m_key;
    QByteArray m_iv;
};

#endif // QAESENCRYPTION_H
