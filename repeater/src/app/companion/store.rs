//! The message store: one pool of [`MAX_MSGS`] messages shared by all stored
//! channels, plus the repeated copies ("echoes") heard of our own messages.
//! No dependencies besides `alloc`, so it can be tested on the host.

use alloc::{string::String, vec::Vec};

pub const MAX_MSGS: usize = 200;
pub const MAX_ECHO_SLOTS: usize = 8;
pub const MAX_ECHOES_PER_MSG: usize = 4;
pub const MAX_PATH_BYTES: usize = 64;
pub const MAX_TEXT_BYTES: usize = 163;

pub const KIND_RECEIVED: u8 = 0;
pub const KIND_MINE: u8 = 1;
pub const KIND_SYSTEM: u8 = 2;

/// Own message states.
pub const STATE_QUEUED: u8 = 0;
pub const STATE_TRANSMITTED: u8 = 1;
pub const STATE_REPEATED: u8 = 2;

#[derive(Clone, Debug)]
pub struct ChatMsg {
    pub id: u32,
    pub ts: u32,
    /// Channel tag: the first two bytes of the channel key.
    pub ch: u16,
    pub hops: u8,
    pub kind: u8,
    pub state: u8,
    pub echo: u8,
    pub retries: u8,
    pub fail: u8,
    /// Raw path length byte: hash size code in the top two bits, hop count below.
    pub plen: u8,
    /// SNR of the last hop, in quarter dB.
    pub snr: i8,
    pub path: Vec<u8>,
    pub text: String,
}

pub struct NewMsg<'a> {
    pub ts: u32,
    pub hops: u8,
    pub kind: u8,
    pub text: &'a str,
    pub tag: u16,
    pub plen: u8,
    pub snr: i8,
    pub path: &'a [u8],
}

#[derive(Clone, Debug)]
pub struct EchoRec {
    pub plen: u8,
    pub snr: i8,
    pub path: Vec<u8>,
}

#[derive(Clone, Debug)]
pub struct EchoSlot {
    pub id: u32,
    pub recs: Vec<EchoRec>,
}

pub struct Store {
    msgs: Vec<ChatMsg>,
    next_id: u32,
    echoes: Vec<EchoSlot>,
    echo_next: usize,
}

impl Default for Store {
    fn default() -> Self {
        Self::new()
    }
}

impl Store {
    pub fn new() -> Self {
        Self {
            msgs: Vec::new(),
            next_id: 1,
            echoes: Vec::new(),
            echo_next: 0,
        }
    }

    pub fn count(&self) -> usize {
        self.msgs.len()
    }

    /// Highest id handed out so far (0 when none).
    pub fn last_id(&self) -> u32 {
        self.next_id - 1
    }

    pub fn get(&self, id: u32) -> Option<&ChatMsg> {
        if id == 0 {
            return None;
        }
        self.msgs.iter().find(|m| m.id == id)
    }

    fn get_mut(&mut self, id: u32) -> Option<&mut ChatMsg> {
        if id == 0 {
            return None;
        }
        self.msgs.iter_mut().find(|m| m.id == id)
    }

    /// Index of the slot for a new message of channel `tag`: room if there is
    /// any, otherwise the oldest message of the channel that holds the most
    /// (the new message's channel wins a tie), so channels share the pool
    /// fairly: 1 channel = 200, 2 = 100 each, 3 = 66 each.
    fn victim_for(&self, tag: u16) -> usize {
        let mut counts: Vec<(u16, usize)> = Vec::new();
        for m in &self.msgs {
            match counts.iter_mut().find(|(t, _)| *t == m.ch) {
                Some((_, n)) => *n += 1,
                None => counts.push((m.ch, 1)),
            }
        }
        let mut victim = tag;
        let mut best = 0;
        for &(t, n) in &counts {
            if n > best {
                best = n;
                victim = t;
            }
        }
        for &(t, n) in &counts {
            if t == tag && n == best {
                victim = tag;
            }
        }
        let mut oldest: Option<usize> = None;
        for (i, m) in self.msgs.iter().enumerate() {
            if m.ch == victim && oldest.is_none_or(|o| m.id < self.msgs[o].id) {
                oldest = Some(i);
            }
        }
        oldest.unwrap_or(0)
    }

    pub fn add(&mut self, new: NewMsg<'_>) -> u32 {
        let id = self.next_id;
        self.next_id = self.next_id.wrapping_add(1).max(1);
        let path_len = new.path.len().min(MAX_PATH_BYTES);
        let msg = ChatMsg {
            id,
            ts: new.ts,
            ch: new.tag,
            hops: new.hops,
            kind: new.kind,
            state: STATE_QUEUED,
            echo: 0,
            retries: 0,
            fail: 0,
            plen: new.plen,
            snr: new.snr,
            path: new.path[..path_len].to_vec(),
            text: String::from(super::text::truncate_bytes(new.text, MAX_TEXT_BYTES)),
        };
        if self.msgs.len() < MAX_MSGS {
            self.msgs.push(msg);
        } else {
            let slot = self.victim_for(new.tag);
            self.msgs[slot] = msg;
        }
        id
    }

    /// Updates the delivery state of one of our own messages.
    pub fn mark(&mut self, id: u32, state: u8, is_echo: bool, hops: u8) {
        if let Some(m) = self.get_mut(id).filter(|m| m.kind == KIND_MINE) {
            if state > m.state {
                m.state = state;
            }
            if is_echo {
                if m.echo == 0 {
                    m.hops = hops;
                }
                if m.echo < 99 {
                    m.echo += 1;
                }
            }
        }
    }

    /// State of a message; a message that is gone counts as done.
    pub fn state_of(&self, id: u32) -> u8 {
        self.get(id).map_or(STATE_REPEATED, |m| m.state)
    }

    pub fn set_retry_info(&mut self, id: u32, retries: u8, fail: u8) {
        if let Some(m) = self.get_mut(id).filter(|m| m.kind == KIND_MINE) {
            m.retries = retries;
            m.fail = fail;
        }
    }

    /// Drops the messages of channels that are not in `keep`.
    pub fn purge_except(&mut self, keep: &[u16]) {
        self.msgs.retain(|m| keep.contains(&m.ch));
    }

    /// Indices of the messages of channel `tag`, oldest first.
    pub fn ordered(&self, tag: u16) -> Vec<usize> {
        let mut idx: Vec<usize> = self
            .msgs
            .iter()
            .enumerate()
            .filter(|(_, m)| m.ch == tag)
            .map(|(i, _)| i)
            .collect();
        idx.sort_by_key(|&i| self.msgs[i].id);
        idx
    }

    pub fn at(&self, index: usize) -> &ChatMsg {
        &self.msgs[index]
    }

    pub fn echo_init(&mut self, id: u32) {
        let slot = EchoSlot {
            id,
            recs: Vec::new(),
        };
        if self.echoes.len() < MAX_ECHO_SLOTS {
            self.echoes.push(slot);
            self.echo_next = self.echoes.len() % MAX_ECHO_SLOTS;
        } else {
            self.echoes[self.echo_next] = slot;
            self.echo_next = (self.echo_next + 1) % MAX_ECHO_SLOTS;
        }
    }

    pub fn echo_add(&mut self, id: u32, plen: u8, snr: i8, path: &[u8]) {
        if let Some(slot) = self.echoes.iter_mut().find(|s| s.id == id)
            && slot.recs.len() < MAX_ECHOES_PER_MSG
        {
            let n = path.len().min(MAX_PATH_BYTES);
            slot.recs.push(EchoRec {
                plen,
                snr,
                path: path[..n].to_vec(),
            });
        }
    }

    pub fn echoes_of(&self, id: u32) -> Option<&EchoSlot> {
        self.echoes.iter().find(|s| s.id == id)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn add(store: &mut Store, tag: u16, text: &str) -> u32 {
        store.add(NewMsg {
            ts: 1,
            hops: 0,
            kind: KIND_RECEIVED,
            text,
            tag,
            plen: 0,
            snr: 0,
            path: &[],
        })
    }

    #[test]
    fn ids_increase_and_messages_are_found() {
        let mut s = Store::new();
        let a = add(&mut s, 1, "a");
        let b = add(&mut s, 1, "b");
        assert_eq!((a, b), (1, 2));
        assert_eq!(s.get(b).unwrap().text, "b");
        assert!(s.get(0).is_none());
        assert!(s.get(99).is_none());
        assert_eq!(s.last_id(), 2);
    }

    #[test]
    fn single_channel_keeps_the_newest_200() {
        let mut s = Store::new();
        for i in 0..250 {
            add(&mut s, 7, &alloc::format!("m{i}"));
        }
        assert_eq!(s.count(), MAX_MSGS);
        assert!(s.get(1).is_none());
        assert!(s.get(50).is_none());
        assert!(s.get(51).is_some());
        assert!(s.get(250).is_some());
    }

    #[test]
    fn two_channels_share_the_pool_fairly() {
        let mut s = Store::new();
        for _ in 0..200 {
            add(&mut s, 1, "x");
        }
        // channel 2 arrives: it takes room from channel 1 until they are equal
        for _ in 0..150 {
            add(&mut s, 2, "y");
        }
        let n1 = s.ordered(1).len();
        let n2 = s.ordered(2).len();
        assert_eq!(n1 + n2, MAX_MSGS);
        assert_eq!(n2, 150.min(MAX_MSGS - n1));
        // keep adding to both: they converge on 100 each
        for _ in 0..300 {
            add(&mut s, 1, "x");
            add(&mut s, 2, "y");
        }
        assert_eq!(s.ordered(1).len(), 100);
        assert_eq!(s.ordered(2).len(), 100);
    }

    #[test]
    fn quiet_channel_does_not_waste_room() {
        let mut s = Store::new();
        add(&mut s, 2, "rare");
        for _ in 0..500 {
            add(&mut s, 1, "busy");
        }
        assert_eq!(s.ordered(2).len(), 1);
        assert_eq!(s.ordered(1).len(), MAX_MSGS - 1);
    }

    #[test]
    fn ordered_is_oldest_first_after_wraparound() {
        let mut s = Store::new();
        for _ in 0..205 {
            add(&mut s, 1, "x");
        }
        let ids: Vec<u32> = s.ordered(1).iter().map(|&i| s.at(i).id).collect();
        let mut sorted = ids.clone();
        sorted.sort();
        assert_eq!(ids, sorted);
        assert_eq!(ids[0], 6);
        assert_eq!(*ids.last().unwrap(), 205);
    }

    #[test]
    fn mark_only_touches_own_messages_and_never_goes_back() {
        let mut s = Store::new();
        let other = add(&mut s, 1, "theirs");
        let mine = s.add(NewMsg {
            ts: 1,
            hops: 0,
            kind: KIND_MINE,
            text: "me: hi",
            tag: 1,
            plen: 0,
            snr: 0,
            path: &[],
        });
        s.mark(other, STATE_REPEATED, true, 3);
        assert_eq!(s.get(other).unwrap().state, STATE_QUEUED);
        s.mark(mine, STATE_REPEATED, true, 2);
        s.mark(mine, STATE_TRANSMITTED, false, 0);
        let m = s.get(mine).unwrap();
        assert_eq!((m.state, m.echo, m.hops), (STATE_REPEATED, 1, 2));
        s.mark(mine, STATE_REPEATED, true, 5);
        let m = s.get(mine).unwrap();
        assert_eq!((m.echo, m.hops), (2, 2), "hops of the first echo stay");
        assert_eq!(s.state_of(12345), STATE_REPEATED);
    }

    #[test]
    fn purge_keeps_only_wanted_channels() {
        let mut s = Store::new();
        add(&mut s, 1, "a");
        add(&mut s, 2, "b");
        add(&mut s, 3, "c");
        s.purge_except(&[1, 3]);
        assert_eq!(s.count(), 2);
        assert!(s.ordered(2).is_empty());
    }

    #[test]
    fn echoes_are_limited_and_recycled() {
        let mut s = Store::new();
        for id in 1..=10u32 {
            s.echo_init(id);
        }
        assert!(s.echoes_of(1).is_none(), "oldest slot was recycled");
        assert!(s.echoes_of(2).is_none());
        assert!(s.echoes_of(10).is_some());
        for _ in 0..6 {
            s.echo_add(10, 0x41, 8, &[1, 2, 3, 4]);
        }
        assert_eq!(s.echoes_of(10).unwrap().recs.len(), MAX_ECHOES_PER_MSG);
    }

    #[test]
    fn long_text_is_cut_on_a_char_boundary() {
        let mut s = Store::new();
        let long = "é".repeat(200);
        let id = add(&mut s, 1, &long);
        let t = &s.get(id).unwrap().text;
        assert!(t.len() <= MAX_TEXT_BYTES);
        assert!(t.chars().all(|c| c == 'é'));
    }
}
