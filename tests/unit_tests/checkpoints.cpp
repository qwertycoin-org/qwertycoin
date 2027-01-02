// Copyright (c) 2014-2022, The Monero Project
// Copyright (c) 2026, The Qwertycoin Project
// 
// All rights reserved.
// 
// Redistribution and use in source and binary forms, with or without modification, are
// permitted provided that the following conditions are met:
// 
// 1. Redistributions of source code must retain the above copyright notice, this list of
//    conditions and the following disclaimer.
// 
// 2. Redistributions in binary form must reproduce the above copyright notice, this list
//    of conditions and the following disclaimer in the documentation and/or other
//    materials provided with the distribution.
// 
// 3. Neither the name of the copyright holder nor the names of its contributors may be
//    used to endorse or promote products derived from this software without specific
//    prior written permission.
// 
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY
// EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
// MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL
// THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
// PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
// INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
// STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
// THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
// 
// Parts of this file are originally copyright (c) 2012-2013 The Cryptonote developers

#include "gtest/gtest.h"

#include "cryptonote_config.h"
#include "checkpoints/checkpoints.cpp"

#include <array>

using namespace cryptonote;

namespace
{
  struct expected_checkpoint
  {
    uint64_t height;
    const char* hash;
    const char* cumulative_difficulty;
  };

  constexpr std::array<expected_checkpoint, 109> expected_mainnet_checkpoints{{
    {0,    "4f95857586e2c66063c277370eda99cd75897d773af09f0c3cd1e22f7e87db39", "0x1"},
    {719,  "69cf9a283099298d1ea9c71b14b0f1d73c7ca81c87e4a2303c1ea91ff8c5b68d", "0xde51cae4"},
    {1439, "019b6a911b0fd41f6e83740f1c4c3fc83f5299339b62cb532b48c97b1e2c35f1", "0x3705926df"},
    {2159, "011bdb8505cc457a3b4be6deccd8fb7fcd55849075b67cbac1f1601b034860a0", "0x7a9125791"},
    {2879, "cc954d4cb4352affc224a9191fb356932e4a9ec405e89b4932654fb1737a50d0", "0x13e28e554a"},
    {3599, "75c7cff8db59f803962fa86ab79a7429ebd3cd2025968bbe80d5744554ba35db", "0x246cae087a"},
    {4319, "b1be6607441fdd441264f5827401207e58052937f7a600287b442c1808d4160e", "0x39566a3802"},
    {5039, "55ac2256275255e99628c19e9fbfb3eb8708016a68af87f9d327f253ea150ecc", "0x4a90d5fca8"},
    {5759, "a39a08b8d95157e6ea39e33e91a2a7c1f25141db36f931911629b9e96d61737b", "0x5b4dc1a177"},
    {6479, "4c4d825d6c1d56e4a173658c7e5dd001d76050ff6b620407d74f5069f3d12996", "0x6c49228c02"},
    {7199, "5f69ac8432e5572d55a4cfca05c4cdef3964a95a09fe4b61ecb384908075072e", "0x7d83b8cccc"},
    {7919, "ae157dc07f24fb8075cfda96bcff3e0c2c303c07f09b37674465ba47a3719b9e", "0x908fdebe23"},
    {8639, "d60ea59c24852ef0c1bc12e25954550bae4592e94437182c0fc14c3755f3015c", "0xa30db806e8"},
    {9359, "1a19876876537d20a2eea9ff6bfb1e55beb9687a666737ad462c28d870a31c4c", "0xb153f7b7cd"},
    {10079, "24a4a4dca58f94bcdeac71795ce0e434023d9dfc086b72b40238dadd5f690998", "0xbb0d648773"},
    {10799, "4c9b3093213620d56a5a26bf58a2a7423e212cd2bc0483eb3c8ca84f8346f5ed", "0xc4611179c0"},
    {11519, "65abb7baad939246dc1dd9c0b5ac04f0e3cd5bc0ee1dca34a6abd873eabda935", "0xcde8b8a389"},
    {12239, "e515a18cdcb584963c19ce289ed064c8bb78d8b51920363e97847da9d6ca01dd", "0xe00312c3d8"},
    {12959, "6959c12d91fecf28a50d629ac5a2a18b37a64d7cde3a5327605792ced3f0300f", "0xfbfe2feaa0"},
    {13679, "a6b9075826b44e14aeb4c3fb2c55d440fe79ef6b5601d7655ca90f1c6ef52ff2", "0x118e0339a47"},
    {14399, "56cbd63c9d17270f553f5ecb56b211f183494e13bb225672b02dda76a7e4f9ee", "0x136f1dacfa2"},
    {15119, "7220cff68f89e75718948e2208cc61426180f5388fd2de5193d22ce284620526", "0x15a0ea5d9da"},
    {15839, "da196c6bfe5d25ca7a2c292ed7569add1a52baffd59ca2bc1b023dd4658708b2", "0x17be5c8170a"},
    {16559, "8d5f2b38f90260e2f1845e3987ec9f471bf58564b2f0d93602b7f0dbdac81f58", "0x1a52f36c67d"},
    {17279, "530dfec4570e59d75b6c91138c04b2eb1ac371f453f670c21af47cfbbdf13898", "0x1caa4ca2d0b"},
    {17999, "0872682cfa0da18a74e120a87aabfc3e577cb4788b6b205a58d93420f79bd662", "0x1ed19db6cbd"},
    {18719, "945a7de00e4b7b068126798c0ec09ec4efae8fd7ff9e674888be37bca8735ae6", "0x208d442be99"},
    {19439, "420601b1815153173c93218329123a9880b45adf119ef9ee0b23ced4dfef5457", "0x233cea81a8a"},
    {20159, "4398911ef51c5b811ec9cb1d0d5573e0daa032888e648d2591429f7a25642799", "0x24e07830570"},
    {20879, "8e47cad1a2ec1fdc5279cb1edfb4b257f29086a2028bf3288eba6947cd0771ef", "0x2600457e393"},
    {21599, "e37634450115b43429452dc120d9ee26c2aba74326c4a594db8ea1d85c31dc00", "0x2700e6d87d7"},
    {21600, "459877a4083844295a54c52197e2e74f9e912ca055f9262841f7ab340bac35a2", "0x27013be15c9"},
    {22319, "45b311b0a6be0cfa50661494228021d9ff9a41f00d5d18487ec4b24c54835ad1", "0x28065e5b322"},
    {23039, "cb30509efe6dbe1641578dd6a8f28944272f7281228ce4fcf00f7b6c38b78345", "0x2923e77ff2e"},
    {23759, "400d01aac8813d4266eacd95c9ad539f77f377787e5e5d09fb3d5cb8be4258ad", "0x29f548995f3"},
    {24479, "8bf8433b1bd11881acf71f750af9da264749126865fc8b170b41cc2979711e28", "0x2ad2f01f417"},
    {25199, "28d4f0c224cd7ba84ecca9c64c36763ad38cdd4b8c830b2e9a0338e719e0b19c", "0x2ba9342a571"},
    {25919, "152427834b4352c836b94620114c9594a8f1e4394669ce594b9db0b153606e23", "0x2c86a5fc17f"},
    {26639, "23f9718efdb5b8fdd84bc1378fa2a9d28c810c04dd986b19e916a93fa9560f64", "0x2d1085577ac"},
    {27359, "42be2bf41a3c6b098332203342c72c9334f5d4d84e43f822eff52e6ed7d405bf", "0x2d90b126250"},
    {28079, "97d0ba66793444def007f4884f17591900d616b1e51daa1c1268c7624893195c", "0x2de9fb17a04"},
    {28799, "ffa3bb6be59c98d8767be76da85ebade66385e0458b203eccc92d205e74a353d", "0x2e52e89879b"},
    {29519, "80f54ee182f0754ef94d22f7d8658ac25cb0a8245a02280b562f6317875adf62", "0x2f1cdceb9be"},
    {30239, "4f434aa70ce19ae392593b28919b2319be8529baf7e58ac9179ce59a3d9113e6", "0x2fe39ed0c2a"},
    {30959, "4b50223a398e534587c56de8580695900728c476dff6d7d44bf6e87577cbaaa5", "0x30b5795e2a9"},
    {31679, "0a085255605a9c1491136b16ae64e461c8b8fcb05c115911bcc6294a5d9296c8", "0x3132c3d78e4"},
    {32399, "c3c5c74783ff3101733acb48670bc8f791b628117d4850f7a8f1914866a2f640", "0x31f52a20667"},
    {33119, "91799333a921cffdaa065d2ea1119d670de814e09129cc34b52397edab492b37", "0x327f836c11a"},
    {33839, "192f57c5d37981872b2440bbfdebe7093773bd3153b42337210e095e76bca021", "0x331869fb76a"},
    {34559, "0b862c59a888914d01b7c7f8757b800d8a2078dae8565385cd4a597d7c35c489", "0x339d075d815"},
    {35279, "5f6838f2b768fb10d309b15327420eb3c13de5406cbbb7d260fb677481a1117e", "0x342797ea892"},
    {35999, "413eae32abbae5fb39c9a4c04df3e7db0d90f2123608b7c41262fca149b97a4c", "0x34dfa71e3b2"},
    {36719, "02432721ee6e051196f114d6769b228bd0540e5da55749295685bd517511ce40", "0x3571b70c25b"},
    {37439, "5cde38fc9aee89ff089be774c8b2f985378bd0af51339f590ab84c47a62e36f6", "0x36441279521"},
    {38159, "ed5542d9245a29fdc7893208cafbea22d66971333cc6f151486fe7296a149b9e", "0x371d37e8414"},
    {38879, "a6798b18d8cfe3663683999f095391f7beb8b1660a6b659e5c37830f862c1cda", "0x37bbc7b38cf"},
    {39599, "600fe37480ad24ffece86c62a5d920c77c488a25f4224c41fe31dbbcbf0d43e0", "0x3889f716982"},
    {40319, "4eb7402bd8f65f18f47af0e01b3ddb6c59a579810167c34d4ed8fdb4f81b7b57", "0x392d576be25"},
    {41039, "8d328cc39078c82ee745a1e96e35a0f7b83e263259e6d086121bd2df84555bdd", "0x3a23ce41f1a"},
    {41759, "a50c623d6a747c118821c576f70c2cb745ccd865c0cb6f30cc81c2c1f9a8a2e0", "0x3b172ed68bf"},
    {42479, "89e7d5d80e040e7b38bbf6e900c08ef75f99dbbe1293a3ae6f6591a2955ed1d1", "0x3c1ea29363c"},
    {43199, "ad3014a9ad21bfce01a453ce7bca4cc5794073a546a9d4f1712783deee27bbec", "0x3d00e5e9cc5"},
    {43919, "a638179aea900540d2ed02e5cf5aee67604264312ac8f841f93deb71274cff6d", "0x3dd0587ab2e"},
    {44639, "07ee5ea09c440dd3a86e44a0b0291ed36c79f9b62f2d3f6e86e4c1f7d57a4f38", "0x3e9dde3acbf"},
    {45359, "b531f04872e296b9401198e65df195d723b8e7b200c5ad50a78747f2c5f962f2", "0x3f5b6946c37"},
    {46079, "aac3582824fa1882188bed971080b2073cb0fb112847557d281362d9aaea3713", "0x401143e6801"},
    {46799, "5fd2107f9eac0a752340b183e9e83a074941cf0158082e92b66a1af8de2362c0", "0x40a8db37752"},
    {47519, "c6e9f1c85a81920a823a81d581d299ef03329e85a13bc4c61d3d582fb6fc0ab5", "0x413ea487e5a"},
    {48239, "a178da2bd6f44868af604aff86e62ea9156d075adca9217b62fb06328ffda669", "0x41c89ebc34a"},
    {48959, "6893730e4bbd4affd2eb64dc3de25cd279b8d40f0bfad63d69b404c22771fb08", "0x4260aec65dd"},
    {49679, "a0cd15ced4583375433b2b4b1ec361c2268dac6e2dc207d1da8fcbd1cd12f4c8", "0x42f7dc75e4f"},
    {50399, "0b09152c2c051f0fda4b2f802a1a860e0a1ab6eeec44d1a2cca991fd6976cf0c", "0x437b766483c"},
    {51119, "14aa1478f732867821d4d0dbaa04b326c98bfbae93c33597255564bf059a92e3", "0x43ec9bc623f"},
    {51839, "8a938acd7c777b06f50cb55f28fe1e2b214a28064144e45019f7e4babeccf829", "0x444e6c774ab"},
    {52559, "f9e657c868238c2186498d99acb7f9861a7dfae660340f19efa12ff8af4f9303", "0x44b82bb0809"},
    {53279, "c091572c69013a8da78af4f4d06c258d2cf47c7cbe50ed37fb0741a56decb6f4", "0x451efc7b2bc"},
    {53999, "cf192fe549b5cd16d305554fd9ab876d7cb18d3607a2715ada5821f936790d86", "0x45ac883424c"},
    {54719, "0310ff0b6e67f71f7545940b54651b8dc2c523464d6f0b43ba7ce9f7bb9376fc", "0x46de02e163a"},
    {55439, "59a8eed095387d61a0e07c22b86634b775a7e7761ea8916605d096abdcf3677f", "0x47538e63031"},
    {56159, "ffe19c3a186a75cedce20b2d58ee9aba93945293096944d215c0536a39dd201a", "0x47b23527516"},
    {56879, "c9c7d268cbe0ed0a56725715094b005b318058a6790b14127371eea806b95319", "0x48135d81c44"},
    {57599, "81f072e0b59cf02b522321f2ed3a7570aaf22cb8728434468dde2c789645543c", "0x48827c88a2f"},
    {58319, "db5150a65d30b05df81ec44c2c1a5466355d51001341967935ad61b5af493ebc", "0x48f782ba309"},
    {59039, "603c6c10ff02a8d6606c491ec02677246ba9e76e6db34f3c1888cee27d4a4a37", "0x49727d6644d"},
    {59759, "f7504943c6f9bc08450948eebcfbd79f35557464f504a922ba88cc35a83c9d67", "0x49fb3268813"},
    {60479, "1d39fb5689ab74a2405b442d67adf617c15c4babadb53cdc1b53a4772c6e022d", "0x4a904e9100e"},
    {61199, "13e42baf9d1d7f20cb3a9a55e6be4efe7b527cfa03a7e0004ec3766e0c7d6e46", "0x4b57292c028"},
    {61919, "2e3b4df2a16104a39a2ab0eff7ac1dd02607c0f41a804f0c933dcc977418d066", "0x4c11563ab99"},
    {62639, "120db4dbe4a72f52224b5d20edb261577c22d29c2a6b6caaf491b62f45286e50", "0x4caac1c1f19"},
    {63359, "ad534b864e56d7c7f6d1ba6c3c63b3c62c0bd07936afc11cae033f653ac041e8", "0x4d80a6e820a"},
    {64079, "60ae4aeb206b14fb7778bc0985b827547f2ba44848a551798176e53b02eea5fc", "0x4dfd6f1190b"},
    {64799, "52ae67c7917a3874f1fa72ada243695f6c8d0da3b0a72accf1cf24b674636cdb", "0x4e5ac7d8355"},
    {65519, "5e05099a9c118ae57380475b2c84904ecfca9024dc354bf63cd89375d4a6a5e0", "0x4eb6ebd5997"},
    {66239, "e3234dfe758526b3206705d2e89a0b7a6dd878ccc47ec8f3fafecf6f71a29ce5", "0x4f119b098af"},
    {66959, "6a714a79d866fcefcd3cb947fcdba68c8c365c823b146bcc17b304ac1e246e45", "0x4f6c793ba78"},
    {67679, "3fdc1f8dfe6dcc878ae74cda05c476681f7e74c6752c40cf66d45ac8e005349e", "0x4fbfdf42184"},
    {68399, "8ee013b900ab56d593a961d2c1df6caab1a3fc6997270bde08cfb5345f129cf3", "0x502ca5ac30f"},
    {69119, "0d3e5eec7f3779a2b03bf76c29171b4384aa35728e66eade3a1afad1a10ef201", "0x508f5873dfc"},
    {69839, "b059edeb938bbad3f9c00137e073462bc7eb78b8604d388b17d4744eef344a3e", "0x50cf4e33db2"},
    {70559, "47c52456eebd20c5f212171aec45a18b01e13f8e5ba08be5e1e359e3fa4b06f1", "0x511213111e4"},
    {71279, "1ac44caba1835756ed5f2e0678621327126d4134e393bbb85e0fca8974b17a7d", "0x5155a385f64"},
    {71999, "29ec03df18ef928d283412a2de27b12b9c2b7baa18ee03f49703211c9e0ac9b5", "0x51983a7fc3f"},
    {72719, "bc8ffaa11a431dcef5e2ed761171374cadfe5368285fb138edc16d55d12f87d2", "0x51db7530d88"},
    {73439, "5ac55ed094957731556e0a3e88c96a3756cbfbf02e5b572da7677a05970f435a", "0x520a33bf92d"},
    {74159, "e87ece9d13a9608ff115947927cce9239a47ddc205f3dd04a982c04ba63524a9", "0x522ef7e346d"},
    {74879, "d234482f3fed8e16567ea8f3214b9e6b2e36387f6b3914a3c8bb269125e7bc2c", "0x5258421ea28"},
    {75599, "5d80f9b00f42b797f655cd439fb840690172f2cf08275c7ea970d7f5b58426ff", "0x527ecede491"},
    {76319, "63bab6a3d982f6ecc27ef1b2af44013274829fd31f1eaaa6c983e5383535e3b6", "0x52961ee5bcc"},
    {77039, "10828933fd065db1008cc6a92f989d2993355870779f23bf63ec9bc587b9481f", "0x52aefe0af0c"},
  }};
}


TEST(checkpoints_default_mainnet, includes_completed_epose_epoch_boundaries)
{
  checkpoints cp;
  ASSERT_TRUE(cp.init_default_checkpoints(MAINNET));

  ASSERT_EQ(expected_mainnet_checkpoints.size(), cp.get_points().size());
  ASSERT_EQ(expected_mainnet_checkpoints.size(), cp.get_difficulty_points().size());
  const uint64_t latest_checkpoint_height = expected_mainnet_checkpoints.back().height;
  EXPECT_EQ(latest_checkpoint_height, cp.get_max_height());
  EXPECT_TRUE(cp.is_in_checkpoint_zone(latest_checkpoint_height));
  EXPECT_FALSE(cp.is_in_checkpoint_zone(latest_checkpoint_height + 1));

  for (const expected_checkpoint& expected : expected_mainnet_checkpoints)
  {
    crypto::hash expected_hash = crypto::null_hash;
    ASSERT_TRUE(epee::string_tools::hex_to_pod(expected.hash, expected_hash));

    bool is_checkpoint = false;
    EXPECT_TRUE(cp.check_block(expected.height, expected_hash, is_checkpoint));
    EXPECT_TRUE(is_checkpoint);
    EXPECT_EQ(expected_hash, cp.get_points().at(expected.height));
    EXPECT_EQ(difficulty_type(expected.cumulative_difficulty), cp.get_difficulty_points().at(expected.height));

    if (expected.height != 0 && expected.height != QWC_EPOSE_RELAY_HARDENING_HEIGHT)
    {
      EXPECT_EQ(719u, expected.height % 720u);
    }
  }
}

TEST(checkpoints_default_mainnet, rejects_conflicts_at_or_below_latest_checkpoint)
{
  checkpoints cp;
  ASSERT_TRUE(cp.init_default_checkpoints(MAINNET));

  for (const expected_checkpoint& expected : expected_mainnet_checkpoints)
  {
    bool is_checkpoint = false;
    EXPECT_FALSE(cp.check_block(expected.height, crypto::null_hash, is_checkpoint));
    EXPECT_TRUE(is_checkpoint);
  }

  const uint64_t latest_checkpoint_height = expected_mainnet_checkpoints.back().height;
  EXPECT_FALSE(cp.is_alternative_block_allowed(latest_checkpoint_height, latest_checkpoint_height));
  EXPECT_FALSE(cp.is_alternative_block_allowed(latest_checkpoint_height + 1000, latest_checkpoint_height));
  EXPECT_TRUE(cp.is_alternative_block_allowed(latest_checkpoint_height, latest_checkpoint_height + 1));
  EXPECT_TRUE(cp.is_alternative_block_allowed(latest_checkpoint_height + 1000, latest_checkpoint_height + 1));
}


TEST(checkpoints_is_alternative_block_allowed, handles_empty_checkpoints)
{
  checkpoints cp;

  ASSERT_FALSE(cp.is_alternative_block_allowed(0, 0));

  ASSERT_TRUE(cp.is_alternative_block_allowed(1, 1));
  ASSERT_TRUE(cp.is_alternative_block_allowed(1, 9));
  ASSERT_TRUE(cp.is_alternative_block_allowed(9, 1));
}

TEST(checkpoints_is_alternative_block_allowed, handles_one_checkpoint)
{
  checkpoints cp;
  ASSERT_TRUE(cp.add_checkpoint(5, "0000000000000000000000000000000000000000000000000000000000000000"));

  ASSERT_FALSE(cp.is_alternative_block_allowed(0, 0));

  ASSERT_TRUE (cp.is_alternative_block_allowed(1, 1));
  ASSERT_TRUE (cp.is_alternative_block_allowed(1, 4));
  ASSERT_TRUE (cp.is_alternative_block_allowed(1, 5));
  ASSERT_TRUE (cp.is_alternative_block_allowed(1, 6));
  ASSERT_TRUE (cp.is_alternative_block_allowed(1, 9));

  ASSERT_TRUE (cp.is_alternative_block_allowed(4, 1));
  ASSERT_TRUE (cp.is_alternative_block_allowed(4, 4));
  ASSERT_TRUE (cp.is_alternative_block_allowed(4, 5));
  ASSERT_TRUE (cp.is_alternative_block_allowed(4, 6));
  ASSERT_TRUE (cp.is_alternative_block_allowed(4, 9));

  ASSERT_FALSE(cp.is_alternative_block_allowed(5, 1));
  ASSERT_FALSE(cp.is_alternative_block_allowed(5, 4));
  ASSERT_FALSE(cp.is_alternative_block_allowed(5, 5));
  ASSERT_TRUE (cp.is_alternative_block_allowed(5, 6));
  ASSERT_TRUE (cp.is_alternative_block_allowed(5, 9));

  ASSERT_FALSE(cp.is_alternative_block_allowed(6, 1));
  ASSERT_FALSE(cp.is_alternative_block_allowed(6, 4));
  ASSERT_FALSE(cp.is_alternative_block_allowed(6, 5));
  ASSERT_TRUE (cp.is_alternative_block_allowed(6, 6));
  ASSERT_TRUE (cp.is_alternative_block_allowed(6, 9));

  ASSERT_FALSE(cp.is_alternative_block_allowed(9, 1));
  ASSERT_FALSE(cp.is_alternative_block_allowed(9, 4));
  ASSERT_FALSE(cp.is_alternative_block_allowed(9, 5));
  ASSERT_TRUE (cp.is_alternative_block_allowed(9, 6));
  ASSERT_TRUE (cp.is_alternative_block_allowed(9, 9));
}

TEST(checkpoints_is_alternative_block_allowed, handles_two_and_more_checkpoints)
{
  checkpoints cp;
  ASSERT_TRUE(cp.add_checkpoint(5, "0000000000000000000000000000000000000000000000000000000000000000"));
  ASSERT_TRUE(cp.add_checkpoint(9, "0000000000000000000000000000000000000000000000000000000000000000"));

  ASSERT_FALSE(cp.is_alternative_block_allowed(0, 0));

  ASSERT_TRUE (cp.is_alternative_block_allowed(1, 1));
  ASSERT_TRUE (cp.is_alternative_block_allowed(1, 4));
  ASSERT_TRUE (cp.is_alternative_block_allowed(1, 5));
  ASSERT_TRUE (cp.is_alternative_block_allowed(1, 6));
  ASSERT_TRUE (cp.is_alternative_block_allowed(1, 8));
  ASSERT_TRUE (cp.is_alternative_block_allowed(1, 9));
  ASSERT_TRUE (cp.is_alternative_block_allowed(1, 10));
  ASSERT_TRUE (cp.is_alternative_block_allowed(1, 11));

  ASSERT_TRUE (cp.is_alternative_block_allowed(4, 1));
  ASSERT_TRUE (cp.is_alternative_block_allowed(4, 4));
  ASSERT_TRUE (cp.is_alternative_block_allowed(4, 5));
  ASSERT_TRUE (cp.is_alternative_block_allowed(4, 6));
  ASSERT_TRUE (cp.is_alternative_block_allowed(4, 8));
  ASSERT_TRUE (cp.is_alternative_block_allowed(4, 9));
  ASSERT_TRUE (cp.is_alternative_block_allowed(4, 10));
  ASSERT_TRUE (cp.is_alternative_block_allowed(4, 11));

  ASSERT_FALSE(cp.is_alternative_block_allowed(5, 1));
  ASSERT_FALSE(cp.is_alternative_block_allowed(5, 4));
  ASSERT_FALSE(cp.is_alternative_block_allowed(5, 5));
  ASSERT_TRUE (cp.is_alternative_block_allowed(5, 6));
  ASSERT_TRUE (cp.is_alternative_block_allowed(5, 8));
  ASSERT_TRUE (cp.is_alternative_block_allowed(5, 9));
  ASSERT_TRUE (cp.is_alternative_block_allowed(5, 10));
  ASSERT_TRUE (cp.is_alternative_block_allowed(5, 11));

  ASSERT_FALSE(cp.is_alternative_block_allowed(6, 1));
  ASSERT_FALSE(cp.is_alternative_block_allowed(6, 4));
  ASSERT_FALSE(cp.is_alternative_block_allowed(6, 5));
  ASSERT_TRUE (cp.is_alternative_block_allowed(6, 6));
  ASSERT_TRUE (cp.is_alternative_block_allowed(6, 8));
  ASSERT_TRUE (cp.is_alternative_block_allowed(6, 9));
  ASSERT_TRUE (cp.is_alternative_block_allowed(6, 10));
  ASSERT_TRUE (cp.is_alternative_block_allowed(6, 11));

  ASSERT_FALSE(cp.is_alternative_block_allowed(8, 1));
  ASSERT_FALSE(cp.is_alternative_block_allowed(8, 4));
  ASSERT_FALSE(cp.is_alternative_block_allowed(8, 5));
  ASSERT_TRUE (cp.is_alternative_block_allowed(8, 6));
  ASSERT_TRUE (cp.is_alternative_block_allowed(8, 8));
  ASSERT_TRUE (cp.is_alternative_block_allowed(8, 9));
  ASSERT_TRUE (cp.is_alternative_block_allowed(8, 10));
  ASSERT_TRUE (cp.is_alternative_block_allowed(8, 11));

  ASSERT_FALSE(cp.is_alternative_block_allowed(9, 1));
  ASSERT_FALSE(cp.is_alternative_block_allowed(9, 4));
  ASSERT_FALSE(cp.is_alternative_block_allowed(9, 5));
  ASSERT_FALSE(cp.is_alternative_block_allowed(9, 6));
  ASSERT_FALSE(cp.is_alternative_block_allowed(9, 8));
  ASSERT_FALSE(cp.is_alternative_block_allowed(9, 9));
  ASSERT_TRUE (cp.is_alternative_block_allowed(9, 10));
  ASSERT_TRUE (cp.is_alternative_block_allowed(9, 11));

  ASSERT_FALSE(cp.is_alternative_block_allowed(10, 1));
  ASSERT_FALSE(cp.is_alternative_block_allowed(10, 4));
  ASSERT_FALSE(cp.is_alternative_block_allowed(10, 5));
  ASSERT_FALSE(cp.is_alternative_block_allowed(10, 6));
  ASSERT_FALSE(cp.is_alternative_block_allowed(10, 8));
  ASSERT_FALSE(cp.is_alternative_block_allowed(10, 9));
  ASSERT_TRUE (cp.is_alternative_block_allowed(10, 10));
  ASSERT_TRUE (cp.is_alternative_block_allowed(10, 11));

  ASSERT_FALSE(cp.is_alternative_block_allowed(11, 1));
  ASSERT_FALSE(cp.is_alternative_block_allowed(11, 4));
  ASSERT_FALSE(cp.is_alternative_block_allowed(11, 5));
  ASSERT_FALSE(cp.is_alternative_block_allowed(11, 6));
  ASSERT_FALSE(cp.is_alternative_block_allowed(11, 8));
  ASSERT_FALSE(cp.is_alternative_block_allowed(11, 9));
  ASSERT_TRUE (cp.is_alternative_block_allowed(11, 10));
  ASSERT_TRUE (cp.is_alternative_block_allowed(11, 11));
}
