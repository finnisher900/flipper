package com.aegisgaze.data

import androidx.room.ColumnInfo
import androidx.room.Dao
import androidx.room.Entity
import androidx.room.Insert
import androidx.room.PrimaryKey
import androidx.room.Query
import kotlinx.coroutines.flow.Flow

@Entity(tableName = "messages")
data class MessageEntity(
    @PrimaryKey(autoGenerate = true) val id: Long = 0,
    @ColumnInfo(name = "contact_id") val contactId: String,
    @ColumnInfo(name = "content", typeAffinity = ColumnInfo.BLOB) val encryptedContent: ByteArray,
    @ColumnInfo(name = "timestamp") val timestamp: Long,
    @ColumnInfo(name = "is_outgoing") val isOutgoing: Boolean
)

@Dao
interface MessageDao {

    @Query("SELECT * FROM messages WHERE contact_id = :contactId ORDER BY timestamp ASC")
    fun getMessagesForContact(contactId: String): Flow<List<MessageEntity>>

    @Query("SELECT * FROM messages WHERE contact_id = :contactId ORDER BY timestamp DESC LIMIT 1")
    fun getLastMessage(contactId: String): Flow<MessageEntity?>

    @Insert
    suspend fun insertMessage(message: MessageEntity)

    @Query("DELETE FROM messages WHERE contact_id = :contactId")
    suspend fun deleteMessagesForContact(contactId: String)

    @Query("DELETE FROM messages")
    suspend fun deleteAllMessages()
}
