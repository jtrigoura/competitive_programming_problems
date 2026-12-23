class RemoveNthFromEnd {
    // Two pointers n nodes apart: when the first reaches the end, the second is just before the target.
    static ListNode removeNthFromEnd(ListNode head, int n) {
        ListNode first = head, second = head;
        for (int i = 0; i < n; i++) first = first.next;

        if (first == null) return head.next;
        while (first.next != null) {
            first = first.next;
            second = second.next;
        }
        second.next = second.next.next;
        return head;
    }
}
