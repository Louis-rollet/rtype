package org.example.dto;

import org.bson.*;
import org.bson.codecs.BsonDocumentCodec;
import org.bson.codecs.EncoderContext;
import org.bson.io.BasicOutputBuffer;

import java.nio.ByteBuffer;

public record Packet(long type, int order, int checksum, BsonDocument data) {
    public BsonDocument toDocument() {
        BasicOutputBuffer buffer = new BasicOutputBuffer();

        try (BsonBinaryWriter writer = new BsonBinaryWriter(buffer)) {
            BsonDocumentCodec codec = new BsonDocumentCodec();
            codec.encode(writer, data, EncoderContext.builder().isEncodingCollectibleDocument(true).build());
        }

        return new BsonDocument("type", new BsonInt64(type))
                .append("order", new BsonInt32(order))
                .append("checksum", new BsonInt32(checksum))
                .append("data", new BsonBinary(buffer.toByteArray()));
    }
}
