#ifndef PROTOKOL_H
#define PROTOKOL_H

#include <stdint.h>
#include <string>
#include <arpa/inet.h>
#include <cstdio> // snprintf icin

enum ofp_type {
    OFPT_HELLO = 0,
    OFPT_ERROR = 1,
    OFPT_ECHO_REQUEST = 2,
    OFPT_ECHO_REPLY = 3,
    OFPT_VENDOR = 4,
    OFPT_FEATURES_REQUEST = 5,
    OFPT_FEATURES_REPLY = 6,
    OFPT_GET_CONFIG_REQUEST = 7,
    OFPT_GET_CONFIG_REPLY = 8,
    OFPT_SET_CONFIG = 9,
    OFPT_PACKET_IN = 10,  
    OFPT_FLOW_REMOVED = 11,
    OFPT_PORT_STATUS = 12,
    OFPT_PACKET_OUT = 13, 
    OFPT_FLOW_MOD = 14,   
    OFPT_PORT_MOD = 15,
    OFPT_STATS_REQUEST = 16,
    OFPT_STATS_REPLY = 17,
    OFPT_BARRIER_REQUEST = 18,
    OFPT_BARRIER_REPLY = 19,
    OFPT_QUEUE_GET_CONFIG_REQUEST = 20,
    OFPT_QUEUE_GET_CONFIG_REPLY = 21
};


struct ofp_header {
    uint8_t version; 
    uint8_t type; 
    uint16_t length; 
    uint32_t xid;
} __attribute__((packed));

struct ofp_packet_in {
    ofp_header header;
    uint32_t buffer_id; 
    uint16_t total_len; 
    uint16_t in_port;
    uint8_t reason; 
    uint8_t pad; 
    uint8_t data[0]; 
} __attribute__((packed));

struct ofp_action_output {
    uint16_t type; 
    uint16_t len; 
    uint16_t port; 
    uint16_t max_len;
} __attribute__((packed));

struct ofp_packet_out {
    ofp_header header;
    uint32_t buffer_id; 
    uint16_t in_port; 
    uint16_t actions_len;
} __attribute__((packed));


//Kullanilmiyor 
struct ofp_match {
    uint32_t wildcards; 
    uint16_t in_port; 
    uint8_t dl_src[6]; 
    uint8_t dl_dst[6];
    uint16_t dl_vlan; 
    uint8_t dl_vlan_pcp; 
    uint8_t pad1; 
    uint16_t dl_type;
    uint8_t nw_tos; 
    uint8_t nw_proto; 
    uint8_t pad2[2];
    uint32_t nw_src; 
    uint32_t nw_dst; 
    uint16_t tp_src; 
    uint16_t tp_dst;
} __attribute__((packed));


//kullanilmiyor
struct ofp_flow_mod {
    ofp_header header; 
    ofp_match match; 
    uint64_t cookie; 
    uint16_t command;
    uint16_t idle_timeout; 
    uint16_t hard_timeout; 
    uint16_t priority;
    uint32_t buffer_id; 
    uint16_t out_port; 
    uint16_t flags;
} __attribute__((packed));

struct ethernet_header {
    uint8_t dmac[6]; 
    uint8_t smac[6]; 
    uint16_t eth_type;
} __attribute__((packed));

struct ipv4_header {
    uint8_t version_ihl; 
    uint8_t tos; 
    uint16_t total_len; 
    uint16_t id;
    uint16_t flags_offset; 
    uint8_t ttl; 
    uint8_t protocol; 
    uint16_t checksum;
    uint32_t src_ip; 
    uint32_t dst_ip;
} __attribute__((packed));

struct arp_header {
    uint16_t htype; 
    uint16_t ptype; 
    uint8_t hlen;   
    uint8_t plen;   
    uint16_t opcode;
    uint8_t sender_mac[6];
    uint32_t sender_ip;
    uint8_t target_mac[6];
    uint32_t target_ip;
} __attribute__((packed));


class ProtokolYardimcisi {
public:
    static std::string ipToString(uint32_t ip) {
        struct in_addr ip_addr;
        ip_addr.s_addr = ip;
        return std::string(inet_ntoa(ip_addr));
    }
};

#endif