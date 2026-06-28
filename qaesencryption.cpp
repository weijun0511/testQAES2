/**
 *  AES Crypto - Qt 5.15.2 + OpenSSL 1.1.1w
 *
 *  AES-256-CBC 加解密類別
 *
 */

#include "qaesencryption.h"

QAESEncryption::QAESEncryption(const QByteArray &key, const QByteArray &iv) :
    m_key(key), m_iv(iv)
{
    // Key 不足 32 bytes 補 0，超過截斷
    m_key = m_key.leftJustified(32, '\0', true);
    // IV 不足 16 bytes 補 0，超過截斷
    m_iv  = m_iv.leftJustified(16, '\0', true);
}

QString QAESEncryption::encrypt(const QString &plainText)
{
    QByteArray input = plainText.toUtf8();

    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        qDebug() << "[QAESEncryption] 建立 context 失敗";
        return QString();
    }

    // AES-256-CBC 加密初始化
    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr,
                           (unsigned char*)m_key.constData(),
                           (unsigned char*)m_iv.constData()) != 1) {
        qDebug() << "[QAESEncryption] EncryptInit 失敗";
        EVP_CIPHER_CTX_free(ctx);
        return QString();
    }

    // 輸出緩衝區：明文長度 + AES_BLOCK_SIZE（16）
    QByteArray output(input.size() + 16, '\0');
    int len = 0, totalLen = 0;

    if (EVP_EncryptUpdate(ctx,
                          (unsigned char*)output.data(), &len,
                          (unsigned char*)input.constData(), input.size()) != 1) {
        qDebug() << "[QAESEncryption] EncryptUpdate 失敗";
        EVP_CIPHER_CTX_free(ctx);
        return QString();
    }
    totalLen += len;

    if (EVP_EncryptFinal_ex(ctx,
                            (unsigned char*)output.data() + totalLen, &len) != 1) {
        qDebug() << "[QAESEncryption] EncryptFinal 失敗";
        EVP_CIPHER_CTX_free(ctx);
        return QString();
    }
    totalLen += len;

    EVP_CIPHER_CTX_free(ctx);

    // 回傳 Base64，方便存入設定檔或資料庫
    return QString::fromLatin1(output.left(totalLen).toBase64());
}

QString QAESEncryption::decrypt(const QString &base64CipherText)
{
    QByteArray input = QByteArray::fromBase64(base64CipherText.toLatin1());

    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        qDebug() << "[QAESEncryption] 建立 context 失敗";
        return QString();
    }

    // AES-256-CBC 解密初始化
    if (EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr,
                           (unsigned char*)m_key.constData(),
                           (unsigned char*)m_iv.constData()) != 1) {
        qDebug() << "[QAESEncryption] DecryptInit 失敗";
        EVP_CIPHER_CTX_free(ctx);
        return QString();
    }

    QByteArray output(input.size() + 16, '\0');
    int len = 0, totalLen = 0;

    if (EVP_DecryptUpdate(ctx,
                          (unsigned char*)output.data(), &len,
                          (unsigned char*)input.constData(), input.size()) != 1) {
        qDebug() << "[QAESEncryption] DecryptUpdate 失敗";
        EVP_CIPHER_CTX_free(ctx);
        return QString();
    }
    totalLen += len;

    if (EVP_DecryptFinal_ex(ctx,
                            (unsigned char*)output.data() + totalLen, &len) != 1) {
        qDebug() << "[QAESEncryption] DecryptFinal 失敗（Key 或 IV 錯誤？）";
        EVP_CIPHER_CTX_free(ctx);
        return QString();
    }
    totalLen += len;

    EVP_CIPHER_CTX_free(ctx);

    return QString::fromUtf8(output.left(totalLen));
}

QByteArray QAESEncryption::generateKey()
{
    QByteArray key(32, '\0');
    RAND_bytes((unsigned char*)key.data(), 32);
    return key;
}

QByteArray QAESEncryption::generateIV()
{
    QByteArray iv(16, '\0');
    RAND_bytes((unsigned char*)iv.data(), 16);
    return iv;
}
