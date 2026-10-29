// Two pointers / sliding window driver.
//
// Requirement: "good" windows are closed under shrinking
// (if [l, r) is good then every sub-window is good).
//
//   can_add(r) : would the current window stay good if element r is appended?
//   add(r)     : append element r to the window
//   remove(l)  : remove element l from the window
//
// Returns R where R[l] = the largest r such that [l, r) is good.
// Total work: O(n) calls to each callback.

template <class CanAdd, class Add, class Remove>
std::vector<int> two_pointers(int n, CanAdd can_add, Add add, Remove remove) {
    std::vector<int> R(n);
    int r = 0;
    for (int l = 0; l < n; l++) {
        if (r < l) r = l;
        while (r < n && can_add(r)) add(r), r++;
        R[l] = r;
        if (r > l) remove(l);
    }
    return R;
}
