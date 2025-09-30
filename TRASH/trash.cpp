    // топик статуса для отправки
    String topicStatus() {
        String t(prefix);
        t += F("/hub/");
        t += id;
        t += F("/status");
        return t;
    }

    // общий топик для подписки
    String topicDiscover() {
        return prefix;
    }

    // топик устройства для подписки
    String topicHub() {
        String t(prefix);
        t += '/';
        t += id;
        t += "/#";
        return t;
    }
	
	
    // ==========================================================================

    void _sendUpdate(GHTREF name, GHTREF value, gh::Client* client = nullptr) {
        Packet p(50);
        p.beginPacket(id, client);
        p.addString(Tag::type, Tag::update);
        p.beginObj(Tag::updates);
        p.beginObj(name);
        p.addStringEsc(Tag::value, value);
        p.endObj();
        p.endObj();
        p.endPacket();
        _send(p, client);
    }
    void _sendGet(GHTREF name, GHTREF text) {
        if (!_running_f || !_allow_send) return;
        String topic = _topicGet(name);
        _sendMQTT(topic, text);
    }
    void _sendMQTT(String& topic, GHTREF text) {
        gh::BridgeData data(text);
        data.topic = topic;
        for (uint8_t i = 0; i < GH_BRIDGE_AMOUNT; i++) {
            if (bridges[i] && bridges[i]->connection() == gh::Connection::MQTT) {
                bridges[i]->send(data);
            }
        }
    }
    // prefix/hub
    String _topicSend() {
        String topic(prefix);
        topic += F("/hub");
        return topic;
    }
    // prefix/hub/client_id/id
    String _topicSend(GHTREF clientID) {
        String topic = _topicSend();
        topic += '/';
        clientID.addString(topic);
        topic += '/';
        topic += id;
        return topic;
    }
    // prefix/hub/id/get/name
    String _topicGet(GHTREF name) {
        String topic(prefix);
        topic += F("/hub/");
        topic += id;
        topic += F("/get/");
        name.addString(topic);
        return topic;
    }
    // prefix/hub/id/status
    String _topicStatus() {
        String topic(prefix);
        topic += F("/hub/");
        topic += id;
        topic += F("/status");
        return topic;
    }
	