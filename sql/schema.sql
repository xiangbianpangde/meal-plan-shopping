-- ============================================================================
-- T2 日常饮食规划与采购清单（饮食采购） - MySQL 表结构骨架
-- @owner: 成员 A
-- 硬约束：SQL 只负责数据持久化与基础查询，严禁承担标签交集、偏好打分、
--         Top-N 排序、策略组餐、去重与替代匹配等核心算法。
-- ============================================================================

CREATE DATABASE IF NOT EXISTS meal_plan_shopping
    DEFAULT CHARACTER SET utf8mb4
    DEFAULT COLLATE utf8mb4_unicode_ci;

USE meal_plan_shopping;

-- 1. 食材主表（对应 Ingredient 层次：Perishable / Staple / Condiment）
CREATE TABLE IF NOT EXISTS ingredients (
    id              BIGINT PRIMARY KEY AUTO_INCREMENT,
    name            VARCHAR(100) NOT NULL UNIQUE,
    kind            ENUM('perishable', 'staple', 'condiment') NOT NULL,
    category_path   VARCHAR(255) NOT NULL DEFAULT '',
    unit            VARCHAR(20)  NOT NULL,
    shelf_life_days INT          NOT NULL,
    substitutable   TINYINT(1)   NOT NULL DEFAULT 0,
    sugar_level     ENUM('low', 'medium', 'high') NOT NULL DEFAULT 'low',
    is_vegetarian   TINYINT(1)   NOT NULL DEFAULT 1,
    allergen_tag    VARCHAR(64)  NOT NULL DEFAULT '',
    created_at      DATETIME     NOT NULL DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB;

-- 2. 食材替代关系表（不要把替代关系塞进菜谱字段）
CREATE TABLE IF NOT EXISTS ingredient_substitutes (
    ingredient_id   BIGINT NOT NULL,
    substitute_id   BIGINT NOT NULL,
    conversion_rate DECIMAL(10, 3) NOT NULL DEFAULT 1.000,
    PRIMARY KEY (ingredient_id, substitute_id),
    FOREIGN KEY (ingredient_id) REFERENCES ingredients(id) ON DELETE CASCADE,
    FOREIGN KEY (substitute_id) REFERENCES ingredients(id) ON DELETE CASCADE
) ENGINE=InnoDB;

-- 3. 库存批次表（FIFO 出库依据 expiry_date + created_at）
CREATE TABLE IF NOT EXISTS inventory_batches (
    id              BIGINT PRIMARY KEY AUTO_INCREMENT,
    ingredient_id   BIGINT NOT NULL,
    batch_code      VARCHAR(64) NOT NULL,
    quantity        DECIMAL(12, 3) NOT NULL,
    expiry_date     DATE NOT NULL,
    purchased_date  DATE NOT NULL,
    FOREIGN KEY (ingredient_id) REFERENCES ingredients(id) ON DELETE CASCADE,
    INDEX idx_batch_ingredient_expiry (ingredient_id, expiry_date)
) ENGINE=InnoDB;

-- 4. 菜谱主表
CREATE TABLE IF NOT EXISTS recipes (
    id              BIGINT PRIMARY KEY AUTO_INCREMENT,
    name            VARCHAR(120) NOT NULL,
    category        VARCHAR(64)  NOT NULL DEFAULT '',
    estimated_cost  DECIMAL(10, 2) NOT NULL DEFAULT 0.00,
    base_rating     DECIMAL(3, 2)  NOT NULL DEFAULT 3.00,
    instructions    TEXT,
    created_at      DATETIME     NOT NULL DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB;

-- 5. 菜谱配料需求表
CREATE TABLE IF NOT EXISTS recipe_items (
    recipe_id       BIGINT NOT NULL,
    ingredient_id   BIGINT NOT NULL,
    quantity        DECIMAL(12, 3) NOT NULL,
    PRIMARY KEY (recipe_id, ingredient_id),
    FOREIGN KEY (recipe_id) REFERENCES recipes(id) ON DELETE CASCADE,
    FOREIGN KEY (ingredient_id) REFERENCES ingredients(id) ON DELETE RESTRICT
) ENGINE=InnoDB;

-- 6. 标签树表与菜谱标签关联表（标签交集在 C++ TagIndex 中计算，不在 SQL 拼接）
CREATE TABLE IF NOT EXISTS tags (
    id              BIGINT PRIMARY KEY AUTO_INCREMENT,
    name            VARCHAR(64) NOT NULL UNIQUE,
    parent_id       BIGINT NULL,
    FOREIGN KEY (parent_id) REFERENCES tags(id) ON DELETE SET NULL
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS recipe_tags (
    recipe_id       BIGINT NOT NULL,
    tag_id          BIGINT NOT NULL,
    PRIMARY KEY (recipe_id, tag_id),
    FOREIGN KEY (recipe_id) REFERENCES recipes(id) ON DELETE CASCADE,
    FOREIGN KEY (tag_id) REFERENCES tags(id) ON DELETE CASCADE
) ENGINE=InnoDB;

-- 7. 饮食计划与计划项（对应 MealPlan / DayPlan）
CREATE TABLE IF NOT EXISTS meal_plans (
    id              BIGINT PRIMARY KEY AUTO_INCREMENT,
    name            VARCHAR(120) NOT NULL,
    start_date      DATE NOT NULL,
    days_count      INT NOT NULL DEFAULT 7,
    created_at      DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS meal_plan_items (
    id              BIGINT PRIMARY KEY AUTO_INCREMENT,
    plan_id         BIGINT NOT NULL,
    day_index       INT NOT NULL,
    meal_slot       ENUM('breakfast', 'lunch', 'dinner') NOT NULL,
    recipe_id       BIGINT NOT NULL,
    FOREIGN KEY (plan_id) REFERENCES meal_plans(id) ON DELETE CASCADE,
    FOREIGN KEY (recipe_id) REFERENCES recipes(id) ON DELETE RESTRICT
) ENGINE=InnoDB;

-- 8. 采购清单记录表（与扣库存同处一个事务边界）
CREATE TABLE IF NOT EXISTS shopping_lists (
    id              BIGINT PRIMARY KEY AUTO_INCREMENT,
    plan_id         BIGINT NULL,
    status          ENUM('draft', 'confirmed', 'purchased') NOT NULL DEFAULT 'draft',
    created_at      DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (plan_id) REFERENCES meal_plans(id) ON DELETE SET NULL
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS shopping_list_items (
    id              BIGINT PRIMARY KEY AUTO_INCREMENT,
    list_id         BIGINT NOT NULL,
    ingredient_id   BIGINT NOT NULL,
    need_quantity   DECIMAL(12, 3) NOT NULL,
    unit            VARCHAR(20) NOT NULL,
    is_urgent       TINYINT(1) NOT NULL DEFAULT 0,
    note            VARCHAR(255) NOT NULL DEFAULT '',
    FOREIGN KEY (list_id) REFERENCES shopping_lists(id) ON DELETE CASCADE,
    FOREIGN KEY (ingredient_id) REFERENCES ingredients(id) ON DELETE RESTRICT
) ENGINE=InnoDB;
