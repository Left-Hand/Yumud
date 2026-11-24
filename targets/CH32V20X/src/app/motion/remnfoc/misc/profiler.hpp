
template<typename Derived, typename Record>
struct [[nodiscard]] alignas(size_t) ProfilerBase {
    Record* data;
    size_t length;
    size_t capacity;

    template<typename Allocator>
    static Option<Derived &> try_from_arena_allocate(Allocator& alloc, size_t capacity) noexcept {
        const size_t nbytes = sizeof(Derived) + capacity * sizeof(Record);
        auto* allocated = static_cast<uint8_t*>(alloc.allocate(nbytes));
        if (!allocated) return None;
        // 对齐偏移（假设 allocated 已满足最大对齐）
        const size_t offset = (sizeof(Derived) + alignof(Record) - 1) & ~(alignof(Record) - 1);
        auto* p_this = new (allocated) Derived{};
        p_this->data = reinterpret_cast<Record*>(allocated + offset);
        p_this->length = 0;
        p_this->capacity = capacity;
        return Some(p_this);
    }

    const Record& nth_record(size_t index) const noexcept {
        if (index >= length) __builtin_abort();
        return data[index];
    }

    const Option<Record&> try_nth_record(size_t index) const noexcept {
        if (index >= length) return None;
        return &data[index];
    }

    void reset(){length = 0;}

    Record * begin() noexcept {return data;}
    Record * end() noexcept {return data + length;}
    const Record * begin() const noexcept {return data;}
    const Record * end() const noexcept {return data + length;}

protected:
    // 禁止复制/移动
    ProfilerBase() = default;
    ~ProfilerBase() = default;
    ProfilerBase(const ProfilerBase&) = delete;
    ProfilerBase& operator=(const ProfilerBase&) = delete;
    ProfilerBase(ProfilerBase&&) = delete;
    ProfilerBase& operator=(ProfilerBase&&) = delete;
};


using ShortString8 = ThriftyInlineString<8>;

struct [[nodiscard]] alignas(size_t) MyRecord final{
    using Id = ShortString8;
    
    ShortString8 name;
    TimerTick entry;
    TimerTick exit;

    MyRecord(ShortString8 _name, TimerTick _entry, TimerTick _exit):
        name(_name), entry(_entry), exit(_exit){;}

    __attribute__((always_inline)) 
    MyRecord(const MyRecord & other){
        const auto p_dst = reinterpret_cast<uint32_t *>(this);
        const auto p_src = reinterpret_cast<const uint32_t *>(&other);
        p_dst[0] = p_src[0];
        p_dst[1] = p_src[1];
        p_dst[2] = p_src[2];
        p_dst[3] = p_src[3];
    }
        
    friend OutputStream & operator <<(OutputStream & ostm, MyRecord & self){
        return ostm << self.name.view() << tmrticks_to_us(self.entry) << tmrticks_to_us(self.exit);
    }
};

struct MyProfiler : public ProfilerBase<MyProfiler, MyRecord> {
    Result<void, void> try_push_record(MyRecord&& record) {
        if (length >= capacity) return Err();
        new (&data[length]) MyRecord(std::move(record));  // 构造
        ++length;
        return Ok();
    }
};



__no_inline auto  profiler_push_record(MyProfiler & profiler, MyRecord && record){
    return profiler.try_push_record(std::move(record));
}
