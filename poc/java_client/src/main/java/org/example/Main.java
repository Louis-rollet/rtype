package org.example;

import io.netty.bootstrap.Bootstrap;
import io.netty.buffer.ByteBuf;
import io.netty.buffer.Unpooled;
import io.netty.channel.*;
import io.netty.channel.nio.NioEventLoopGroup;
import io.netty.channel.socket.DatagramPacket;
import io.netty.channel.socket.nio.NioDatagramChannel;
import org.bson.*;

import org.bson.Document;
import org.bson.codecs.BsonDocumentCodec;
import org.bson.codecs.DecoderContext;
import org.bson.codecs.DocumentCodec;
import org.bson.codecs.EncoderContext;
import org.bson.io.BasicOutputBuffer;
import org.example.dto.Packet;

import java.net.InetSocketAddress;
import java.nio.ByteBuffer;

public class Main {

    public static void main(String[] args) throws Exception {
        EventLoopGroup group = new NioEventLoopGroup();

        try {
            Bootstrap bootstrap = new Bootstrap();
            bootstrap.group(group)
                    .channel(NioDatagramChannel.class)
                    .option(ChannelOption.SO_BROADCAST, true)
                    .handler(new ChannelInitializer<NioDatagramChannel>() {
                        @Override
                        protected void initChannel(NioDatagramChannel ch) {
                            ch.pipeline().addLast(new UdpClientHandler("127.0.0.1", 6666));
                        }
                    });

            Channel channel = bootstrap.remoteAddress("127.0.0.1", 6666).connect().channel();
            System.out.println("UDP client listening for incoming packets on port 6666...");

            channel.closeFuture().await();
        } finally {
            group.shutdownGracefully();
        }
    }
}

class UdpClientHandler extends SimpleChannelInboundHandler<DatagramPacket> {

    private final InetSocketAddress serverAddress;

    public UdpClientHandler(String serverHost, int serverPort) {
        this.serverAddress = new InetSocketAddress(serverHost, serverPort);
    }

    @Override
    public void channelActive(ChannelHandlerContext ctx) {
        Packet connectionPacket = new Packet(0, 0, 5, new BsonDocument());
        byte[] data = documentToBytes(connectionPacket.toDocument());
        ByteBuf buffer = Unpooled.copiedBuffer(data);

        ctx.writeAndFlush(new DatagramPacket(buffer, serverAddress)).addListener(future -> {
            if (future.isSuccess()) {
                System.out.println("Connection packet sent to server: " + serverAddress);
            } else {
                System.err.println("Failed to send connection packet: " + future.cause().getMessage());
            }
        });
    }

    @Override
    protected void channelRead0(ChannelHandlerContext ctx, DatagramPacket packet) throws Exception {
        ByteBuf content = packet.content();
        byte[] data = new byte[content.readableBytes()];
        content.readBytes(data);

        try {
            parseBsonData(data);
        } catch (Exception e) {
            System.err.println("Failed to parse FlexBuffers data: " + e.getMessage());
        }
    }

    private void parseBsonData(byte[] data) {
        Document document = toDocument(data);

        System.out.println("Received packet from server: " + document.toJson());
    }


    public Document toDocument(byte[] data) {
        try (BsonBinaryReader reader = new BsonBinaryReader(ByteBuffer.wrap(data))) {
            DocumentCodec codec = new DocumentCodec();
            return codec.decode(reader, DecoderContext.builder().build());
        } catch (Exception e) {
            throw new RuntimeException("Failed to parse BSON data", e);
        }
    }

    public byte[] documentToBytes(BsonDocument document) {
        BasicOutputBuffer buffer = new BasicOutputBuffer();

        try (BsonBinaryWriter writer = new BsonBinaryWriter(buffer)) {
            BsonDocumentCodec codec = new BsonDocumentCodec();
            codec.encode(writer, document, EncoderContext.builder().isEncodingCollectibleDocument(true).build());
            return buffer.toByteArray();
        }
    }

    @Override
    public void exceptionCaught(ChannelHandlerContext ctx, Throwable cause) {
        cause.printStackTrace();
        ctx.close();
    }
}
